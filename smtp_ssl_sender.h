#ifndef SMTP_SSL_SENDER_H
#define SMTP_SSL_SENDER_H

#include <QString>

/** 使用 QSslSocket 连接 smtp 主机（如 smtp.163.com:465），等价于 Python smtplib.SMTP_SSL + login + sendmail。 */
class SmtpSslSender
{
public:
	/** @return 成功返回 true，失败时 errorMessage 为原因（可为空） */
	static bool sendMail(const QString& host, int port,
		const QString& user, const QString& password,
		const QString& from, const QString& to,
		const QString& subject, const QString& body,
		QString* errorMessage = nullptr);
};

#endif
