#ifndef SMTP_SENDER_H
#define SMTP_SENDER_H

#include <QString>

/** 
 * 不依赖 SSL 的 SMTP 发送器
 * 使用普通 TCP 连接，适用于内网或不需要加密的场景
 * 注意：密码会以明文传输，仅建议在测试环境使用
 */
class SmtpSender
{
public:
    /** 
     * 发送邮件
     * @param host SMTP 服务器地址，如 "smtp.163.com"
     * @param port 端口号 (25 或 587)
     * @param user 用户名（邮箱地址）
     * @param password 密码（可能是授权码）
     * @param from 发件人邮箱
     * @param to 收件人邮箱
     * @param subject 邮件主题
     * @param body 邮件正文
     * @param errorMessage 错误信息输出
     * @param useStartTls 是否尝试 STARTTLS 升级（如果服务器支持）
     * @return 成功返回 true
     */
    static bool sendMail(const QString& host, int port,
        const QString& user, const QString& password,
        const QString& from, const QString& to,
        const QString& subject, const QString& body,
        QString* errorMessage = nullptr,
        bool useStartTls = true);
};

#endif
