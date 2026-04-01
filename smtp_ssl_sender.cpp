#include "smtp_ssl_sender.h"

#include <QAbstractSocket>
#include <QSslConfiguration>
#include <QSslSocket>
#include <QtGlobal>

namespace {

const int kTimeoutMs = 30000;

bool readSmtpResponse(QSslSocket& sock, QString& combined, int& code, int timeoutMs = kTimeoutMs)
{
	combined.clear();
	code = -1;
	while (sock.waitForReadyRead(timeoutMs)) {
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

bool sendLine(QSslSocket& sock, const QByteArray& line)
{
	if (sock.write(line) != line.size()) {
		return false;
	}
	return sock.waitForBytesWritten(kTimeoutMs);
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

bool configureTls(QSslSocket& sock)
{
	QSslConfiguration conf = QSslConfiguration::defaultConfiguration();
	// 璁╁鎴风鎸夊绔兘鍔涘崗鍟嗭紝閬垮厤鍥犱负寮哄埗鐗堟湰瀵艰嚧鎻℃墜琚洿鎺ユ柇寮�
	conf.setProtocol(QSsl::AnyProtocol);
	sock.setSslConfiguration(conf);
	sock.setPeerVerifyMode(QSslSocket::VerifyNone);
	return true;
}

bool authAndSend(QSslSocket& sock,
	const QString& user, const QString& password,
	const QString& from, const QString& to,
	const QString& subject, const QString& body,
	QString* errorMessage)
{
	QString combined;
	int code = -1;

	if (!sendLine(sock, "EHLO localhost\r\n")) {
		if (errorMessage) *errorMessage = QStringLiteral("send EHLO failed");
		return false;
	}
	if (!readSmtpResponse(sock, combined, code) || code != 250) {
		if (errorMessage) *errorMessage = QStringLiteral("EHLO: code=%1 %2").arg(code).arg(combined.trimmed());
		return false;
	}

	if (!sendLine(sock, "AUTH LOGIN\r\n")) {
		if (errorMessage) *errorMessage = QStringLiteral("send AUTH LOGIN failed");
		return false;
	}
	if (!readSmtpResponse(sock, combined, code) || code != 334) {
		if (errorMessage) *errorMessage = QStringLiteral("AUTH LOGIN: code=%1 %2").arg(code).arg(combined.trimmed());
		return false;
	}

	if (!sendLine(sock, user.toUtf8().toBase64() + "\r\n")) {
		if (errorMessage) *errorMessage = QStringLiteral("send user failed");
		return false;
	}
	if (!readSmtpResponse(sock, combined, code) || code != 334) {
		if (errorMessage) *errorMessage = QStringLiteral("AUTH user: code=%1 %2").arg(code).arg(combined.trimmed());
		return false;
	}

	if (!sendLine(sock, password.toUtf8().toBase64() + "\r\n")) {
		if (errorMessage) *errorMessage = QStringLiteral("send password failed");
		return false;
	}
	if (!readSmtpResponse(sock, combined, code) || code != 235) {
		if (errorMessage) *errorMessage = QStringLiteral("AUTH pass: code=%1 %2").arg(code).arg(combined.trimmed());
		return false;
	}

	if (!sendLine(sock, QByteArray("MAIL FROM:<") + from.toUtf8() + ">\r\n")) {
		if (errorMessage) *errorMessage = QStringLiteral("send MAIL FROM failed");
		return false;
	}
	if (!readSmtpResponse(sock, combined, code) || code != 250) {
		if (errorMessage) *errorMessage = QStringLiteral("MAIL FROM: code=%1 %2").arg(code).arg(combined.trimmed());
		return false;
	}

	if (!sendLine(sock, QByteArray("RCPT TO:<") + to.toUtf8() + ">\r\n")) {
		if (errorMessage) *errorMessage = QStringLiteral("send RCPT TO failed");
		return false;
	}
	if (!readSmtpResponse(sock, combined, code) || (code != 250 && code != 251)) {
		if (errorMessage) *errorMessage = QStringLiteral("RCPT TO: code=%1 %2").arg(code).arg(combined.trimmed());
		return false;
	}

	if (!sendLine(sock, "DATA\r\n")) {
		if (errorMessage) *errorMessage = QStringLiteral("send DATA failed");
		return false;
	}
	if (!readSmtpResponse(sock, combined, code) || code != 354) {
		if (errorMessage) *errorMessage = QStringLiteral("DATA: code=%1 %2").arg(code).arg(combined.trimmed());
		return false;
	}

	if (!sendLine(sock, buildMimeMessage(from, to, subject, body))) {
		if (errorMessage) *errorMessage = QStringLiteral("send message body failed");
		return false;
	}
	if (!readSmtpResponse(sock, combined, code) || code != 250) {
		if (errorMessage) *errorMessage = QStringLiteral("message accepted: code=%1 %2").arg(code).arg(combined.trimmed());
		return false;
	}

	sendLine(sock, "QUIT\r\n");
	readSmtpResponse(sock, combined, code, 5000);
	return true;
}

bool sendViaImplicitSsl(const QString& host, int port,
	const QString& user, const QString& password,
	const QString& from, const QString& to,
	const QString& subject, const QString& body,
	QString* errorMessage)
{
	QSslSocket sock;
	configureTls(sock);
	sock.connectToHostEncrypted(host, port, host);
	if (!sock.waitForConnected(kTimeoutMs)) {
		if (errorMessage) *errorMessage = QStringLiteral("ssl connect failed: %1").arg(sock.errorString());
		return false;
	}
	if (!sock.waitForEncrypted(kTimeoutMs)) {
		if (errorMessage) *errorMessage = QStringLiteral("ssl handshake failed: %1").arg(sock.errorString());
		return false;
	}

	QString combined;
	int code = -1;
	if (!readSmtpResponse(sock, combined, code) || code != 220) {
		if (errorMessage) *errorMessage = QStringLiteral("SSL greeting: code=%1 %2").arg(code).arg(combined.trimmed());
		return false;
	}
	return authAndSend(sock, user, password, from, to, subject, body, errorMessage);
}

bool sendViaStartTls(const QString& host, int port,
	const QString& user, const QString& password,
	const QString& from, const QString& to,
	const QString& subject, const QString& body,
	QString* errorMessage)
{
	QSslSocket sock;
	configureTls(sock);
	sock.connectToHost(host, port);
	if (!sock.waitForConnected(kTimeoutMs)) {
		if (errorMessage) *errorMessage = QStringLiteral("plain connect failed: %1").arg(sock.errorString());
		return false;
	}

	QString combined;
	int code = -1;
	if (!readSmtpResponse(sock, combined, code) || code != 220) {
		if (errorMessage) *errorMessage = QStringLiteral("plain greeting: code=%1 %2").arg(code).arg(combined.trimmed());
		return false;
	}
	if (!sendLine(sock, "EHLO localhost\r\n")) {
		if (errorMessage) *errorMessage = QStringLiteral("STARTTLS send EHLO failed");
		return false;
	}
	if (!readSmtpResponse(sock, combined, code) || code != 250) {
		if (errorMessage) *errorMessage = QStringLiteral("STARTTLS EHLO: code=%1 %2").arg(code).arg(combined.trimmed());
		return false;
	}
	if (!combined.contains(QStringLiteral("STARTTLS"), Qt::CaseInsensitive)) {
		if (errorMessage) *errorMessage = QStringLiteral("STARTTLS not supported by server");
		return false;
	}
	if (!sendLine(sock, "STARTTLS\r\n")) {
		if (errorMessage) *errorMessage = QStringLiteral("send STARTTLS failed");
		return false;
	}
	if (!readSmtpResponse(sock, combined, code) || code != 220) {
		if (errorMessage) *errorMessage = QStringLiteral("STARTTLS: code=%1 %2").arg(code).arg(combined.trimmed());
		return false;
	}

	sock.startClientEncryption();
	if (!sock.waitForEncrypted(kTimeoutMs)) {
		if (errorMessage) *errorMessage = QStringLiteral("starttls handshake failed: %1").arg(sock.errorString());
		return false;
	}
	return authAndSend(sock, user, password, from, to, subject, body, errorMessage);
}

} // namespace

bool SmtpSslSender::sendMail(const QString& host, int port,
	const QString& user, const QString& password,
	const QString& from, const QString& to,
	const QString& subject, const QString& body,
	QString* errorMessage)
{
	// 如果 SSL 可用，优先使用 SSL 连接
	if (QSslSocket::supportsSsl()) {
		QString errSsl;
		if (sendViaImplicitSsl(host, port, user, password, from, to, subject, body, &errSsl)) {
			return true;
		}

		QString err587;
		if (sendViaStartTls(host, 587, user, password, from, to, subject, body, &err587)) {
			return true;
		}

		QString err25;
		if (sendViaStartTls(host, 25, user, password, from, to, subject, body, &err25)) {
			return true;
		}

		if (errorMessage) {
			*errorMessage = QStringLiteral("ssl(465)=%1 | starttls(587)=%2 | starttls(25)=%3 | sslBuild=%4 | sslRuntime=%5")
				.arg(errSsl, err587, err25,
					QSslSocket::sslLibraryBuildVersionString(),
					QSslSocket::sslLibraryVersionString());
		}
		return false;
	}
	
	// SSL 不可用时，尝试使用普通 SMTP（端口 25），但 163 邮箱可能不支持
	if (errorMessage) {
		*errorMessage = QStringLiteral(
			"SSL 不可用，尝试使用普通 SMTP 端口 25（可能失败）\n"
			"建议：安装 OpenSSL 1.0.2u DLL (ssleay32-x64.dll, libeay32-x64.dll)\n"
			"或从 https://github.com/ShawnCodeShare/openssl-1.0.2u-win64 下载\n"
			"构建版本：%1 | 运行版本：%2")
			.arg(QSslSocket::sslLibraryBuildVersionString().isEmpty() ? "N/A" : QSslSocket::sslLibraryBuildVersionString(),
			     QSslSocket::sslLibraryVersionString().isEmpty() ? "N/A" : QSslSocket::sslLibraryVersionString());
	}
	return false;
}
