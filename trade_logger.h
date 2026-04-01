#ifndef TRADE_LOGGER_H
#define TRADE_LOGGER_H

#include <QFile>
#include <QMutex>
#include <QString>

class TradeLogger
{
public:
    static TradeLogger& instance();

    void logTrade(const QString& message);
    void logSystem(const QString& message);
    void logMonitor(const QString& message);
    void logError(const QString& message);

private:
    TradeLogger();
    ~TradeLogger();
    TradeLogger(const TradeLogger&) = delete;
    TradeLogger& operator=(const TradeLogger&) = delete;

    void logInternal(const QString& category, const QString& message);
    bool ensureFileReady();

private:
    QFile m_file;
    QString m_fileDate;
    QMutex m_mutex;
};

#endif // TRADE_LOGGER_H
