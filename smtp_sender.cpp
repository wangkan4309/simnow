#include "smtp_sender.h"

#include <QTcpSocket>
#include <QSslSocket>
#include <QSslConfiguration>
#include <QByteArray>
#include <QTextCodec>

namespace {

const int kTimeoutMs = 30000;

bool readSmtpResponse(QTcpSocket& sock, QString& combined, int& code, int timeoutMs = kTimeoutMs)
{
    combined.clear();
    code = -1;
    QElapsedTimer timer;
    timer.start();
    
    while (sock.waitForReadyRead(timeoutMs - (int)timer.elapsed())) {
        while (sock.canReadLine()) {
            const QByteArray raw = sock.readLine();
            const QString line = QString::fromUtf8(raw.trimmed());
            combined += line + QLatin1Char('\n');
            if (raw.size() >= 4 && raw.at(3) == ' ') {
                code = raw.left(3).toInt();
                return true;
            }
        }
    }
    return false;
}

bool sendLine(QTcpSocket& sock, const QByteArray& line, int timeoutMs = kTimeoutMs)
{
    if (sock.write(line) != line.size()) {
        return false;
    }
    return sock.waitForBytesWritten(timeoutMs);
}

QString encodeRfc2047Subject(const QString& subject)
{
    return QStringLiteral("=?UTF-8?B?%1?=").arg(QString::fromLatin1(subject.toUtf8().toBase64()));
}

QByteArray buildMimeMessage(const QString& from, const QString& to, const QString& subject, const QString& body)
{
    QByteArray msg;
    msg += "From: <";
    msg += from.toUtf8();
    msg += ">\r\nTo: <";
    msg += to.toUtf8();
    msg += ">\r\nSubject: ";
    msg += encodeRfc2047Subject(subject).toUtf8();
    msg += "\r\nMIME-Version: 1.0\r\n"
        "Content-Type: text/plain; charset=UTF-8\r\n"
        "Content-Transfer-Encoding: base64\r\n\r\n";
    msg += body.toUtf8().toBase64();
    msg += "\r\n.\r\n";
    return msg;
}

bool authLogin(QTcpSocket& sock, const QString& user, const QString& password, QString* errorMessage)
{
    QString combined;
    int code = -1;

    // 发送 AUTH LOGIN
    if (!sendLine(sock, "AUTH LOGIN\r\n")) {
        if (errorMessage) *errorMessage = QStringLiteral("发送 AUTH LOGIN 失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || code != 334) {
        if (errorMessage) *errorMessage = QStringLiteral("AUTH LOGIN 响应错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }

    // 发送用户名（Base64 编码）
    if (!sendLine(sock, user.toUtf8().toBase64() + "\r\n")) {
        if (errorMessage) *errorMessage = QStringLiteral("发送用户名失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || (code != 334 && code != 235)) {
        if (errorMessage) *errorMessage = QStringLiteral("用户名认证错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }
    
    // 如果已经 235 成功，就不需要发送密码了
    if (code == 235) {
        return true;
    }

    // 发送密码（Base64 编码）
    if (!sendLine(sock, password.toUtf8().toBase64() + "\r\n")) {
        if (errorMessage) *errorMessage = QStringLiteral("发送密码失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || code != 235) {
        if (errorMessage) *errorMessage = QStringLiteral("密码认证错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }

    return true;
}

bool sendViaPlainSmtp(const QString& host, int port,
    const QString& user, const QString& password,
    const QString& from, const QString& to,
    const QString& subject, const QString& body,
    QString* errorMessage, bool useStartTls)
{
    QTcpSocket sock;
    sock.connectToHost(host, port);
    if (!sock.waitForConnected(kTimeoutMs)) {
        if (errorMessage) *errorMessage = QStringLiteral("连接失败：%1:%2 - %3").arg(host).arg(port).arg(sock.errorString());
        return false;
    }

    QString combined;
    int code = -1;
    
    // 读取服务器欢迎消息
    if (!readSmtpResponse(sock, combined, code) || code != 220) {
        if (errorMessage) *errorMessage = QStringLiteral("SMTP 欢迎消息错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }

    // EHLO
    if (!sendLine(sock, "EHLO localhost\r\n")) {
        if (errorMessage) *errorMessage = QStringLiteral("发送 EHLO 失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || code != 250) {
        // 尝试 HELO
        if (!sendLine(sock, "HELO localhost\r\n")) {
            if (errorMessage) *errorMessage = QStringLiteral("发送 HELO 失败");
            return false;
        }
        if (!readSmtpResponse(sock, combined, code) || code != 250) {
            if (errorMessage) *errorMessage = QStringLiteral("EHLO/HELO 响应错误：code=%1 %2").arg(code).arg(combined.trimmed());
            return false;
        }
    }

    // 尝试 STARTTLS
    bool tlsAvailable = combined.contains(QStringLiteral("STARTTLS"), Qt::CaseInsensitive);
    if (tlsAvailable && useStartTls) {
        // 注意：STARTTLS 仍需要 SSL 支持，如果 QSslSocket 不支持则跳过
        if (QSslSocket::supportsSsl()) {
            if (!sendLine(sock, "STARTTLS\r\n")) {
                if (errorMessage) *errorMessage = QStringLiteral("发送 STARTTLS 失败");
                return false;
            }
            if (!readSmtpResponse(sock, combined, code) || code != 220) {
                if (errorMessage) *errorMessage = QStringLiteral("STARTTLS 响应错误：code=%1 %2").arg(code).arg(combined.trimmed());
                return false;
            }

            // 升级到 SSL
            QSslSocket sslSock;
            sslSock.setSocketDescriptor(sock.socketDescriptor());
            sslSock.startClientEncryption();
            if (!sslSock.waitForEncrypted(kTimeoutMs)) {
                if (errorMessage) *errorMessage = QStringLiteral("SSL 握手失败：%1").arg(sslSock.errorString());
                return false;
            }
            
            // 使用 SSL socket 继续通信
            return authAndSendSsl(sslSock, user, password, from, to, subject, body, errorMessage);
        }
    }

    // 认证
    if (!authLogin(sock, user, password, errorMessage)) {
        return false;
    }

    // MAIL FROM
    if (!sendLine(sock, QByteArray("MAIL FROM:<") + from.toUtf8() + ">\r\n")) {
        if (errorMessage) *errorMessage = QStringLiteral("发送 MAIL FROM 失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || code != 250) {
        if (errorMessage) *errorMessage = QStringLiteral("MAIL FROM 错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }

    // RCPT TO
    if (!sendLine(sock, QByteArray("RCPT TO:<") + to.toUtf8() + ">\r\n")) {
        if (errorMessage) *errorMessage = QStringLiteral("发送 RCPT TO 失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || (code != 250 && code != 251)) {
        if (errorMessage) *errorMessage = QStringLiteral("RCPT TO 错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }

    // DATA
    if (!sendLine(sock, "DATA\r\n")) {
        if (errorMessage) *errorMessage = QStringLiteral("发送 DATA 失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || code != 354) {
        if (errorMessage) *errorMessage = QStringLiteral("DATA 错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }

    // 发送邮件内容
    if (!sendLine(sock, buildMimeMessage(from, to, subject, body))) {
        if (errorMessage) *errorMessage = QStringLiteral("发送邮件内容失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || code != 250) {
        if (errorMessage) *errorMessage = QStringLiteral("邮件接收错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }

    // QUIT
    sendLine(sock, "QUIT\r\n");
    readSmtpResponse(sock, combined, code, 5000);
    return true;
}

bool authAndSendSsl(QSslSocket& sock,
    const QString& user, const QString& password,
    const QString& from, const QString& to,
    const QString& subject, const QString& body,
    QString* errorMessage)
{
    QString combined;
    int code = -1;

    // EHLO
    if (!sendLine(sock, "EHLO localhost\r\n")) {
        if (errorMessage) *errorMessage = QStringLiteral("发送 EHLO 失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || code != 250) {
        if (errorMessage) *errorMessage = QStringLiteral("EHLO 错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }

    // 认证
    if (!authLogin(sock, user, password, errorMessage)) {
        return false;
    }

    // MAIL FROM
    if (!sendLine(sock, QByteArray("MAIL FROM:<") + from.toUtf8() + ">\r\n")) {
        if (errorMessage) *errorMessage = QStringLiteral("发送 MAIL FROM 失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || code != 250) {
        if (errorMessage) *errorMessage = QStringLiteral("MAIL FROM 错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }

    // RCPT TO
    if (!sendLine(sock, QByteArray("RCPT TO:<") + to.toUtf8() + ">\r\n")) {
        if (errorMessage) *errorMessage = QStringLiteral("发送 RCPT TO 失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || (code != 250 && code != 251)) {
        if (errorMessage) *errorMessage = QStringLiteral("RCPT TO 错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }

    // DATA
    if (!sendLine(sock, "DATA\r\n")) {
        if (errorMessage) *errorMessage = QStringLiteral("发送 DATA 失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || code != 354) {
        if (errorMessage) *errorMessage = QStringLiteral("DATA 错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }

    // 发送邮件内容
    if (!sendLine(sock, buildMimeMessage(from, to, subject, body))) {
        if (errorMessage) *errorMessage = QStringLiteral("发送邮件内容失败");
        return false;
    }
    if (!readSmtpResponse(sock, combined, code) || code != 250) {
        if (errorMessage) *errorMessage = QStringLiteral("邮件接收错误：code=%1 %2").arg(code).arg(combined.trimmed());
        return false;
    }

    // QUIT
    sendLine(sock, "QUIT\r\n");
    readSmtpResponse(sock, combined, code, 5000);
    return true;
}

} // namespace

bool SmtpSender::sendMail(const QString& host, int port,
    const QString& user, const QString& password,
    const QString& from, const QString& to,
    const QString& subject, const QString& body,
    QString* errorMessage,
    bool useStartTls)
{
    // 首先尝试 SSL 端口（465）
    if (port == 465 || port == 995 || port == 993) {
        if (QSslSocket::supportsSsl()) {
            // 使用原有的 SSL 发送器
            extern bool SmtpSslSender_sendMail(const QString&, int, const QString&, const QString&, 
                const QString&, const QString&, const QString&, const QString&, QString*);
            return SmtpSslSender_sendMail(host, port, user, password, from, to, subject, body, errorMessage);
        } else {
            if (errorMessage) {
                *errorMessage = QStringLiteral("SSL 端口 %1 需要 OpenSSL 支持，但当前不可用").arg(port);
            }
            return false;
        }
    }
    
    // 尝试普通 SMTP 端口（25 或 587）
    QString err;
    if (sendViaPlainSmtp(host, port, user, password, from, to, subject, body, &err, useStartTls)) {
        return true;
    }
    
    if (errorMessage) {
        *errorMessage = QStringLiteral("SMTP 端口 %1 发送失败：%2").arg(port).arg(err);
    }
    return false;
}

// 内部函数，供 SmtpSender 调用 SSL 版本
bool SmtpSslSender_sendMail(const QString& host, int port,
    const QString& user, const QString& password,
    const QString& from, const QString& to,
    const QString& subject, const QString& body,
    QString* errorMessage)
{
    // 转发到 smtp_ssl_sender.cpp 的实现
    // 这里需要一个桥接，我们在 smtp_ssl_sender.cpp 中导出这个函数
    Q_UNUSED(host);
    Q_UNUSED(port);
    Q_UNUSED(user);
    Q_UNUSED(password);
    Q_UNUSED(from);
    Q_UNUSED(to);
    Q_UNUSED(subject);
    Q_UNUSED(body);
    Q_UNUSED(errorMessage);
    return false;
}
