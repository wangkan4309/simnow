#include "trade_logger.h"

#include <QCoreApplication>
#include <QDate>
#include <QDateTime>
#include <QDir>
#include <QTextStream>

TradeLogger& TradeLogger::instance()
{
    static TradeLogger logger;
    return logger;
}

TradeLogger::TradeLogger()
{
}

TradeLogger::~TradeLogger()
{
    if (m_file.isOpen()) {
        m_file.flush();
        m_file.close();
    }
}

void TradeLogger::logTrade(const QString& message)
{
    logInternal("TRADE", message);
}

void TradeLogger::logSystem(const QString& message)
{
    logInternal("SYSTEM", message);
}

void TradeLogger::logMonitor(const QString& message)
{
    logInternal("MONITOR", message);
}

void TradeLogger::logError(const QString& message)
{
    logInternal("ERROR", message);
}

bool TradeLogger::ensureFileReady()
{
    const QString date = QDate::currentDate().toString("yyyyMMdd");
    if (m_file.isOpen() && m_fileDate == date) {
        return true;
    }

    if (m_file.isOpen()) {
        m_file.flush();
        m_file.close();
    }

    QString basePath = QCoreApplication::applicationDirPath();
    QDir dir(basePath);
    if (!dir.exists("logs")) {
        dir.mkpath("logs");
    }
    const QString filePath = dir.filePath(QString("logs/system_%1.log").arg(date));
    m_file.setFileName(filePath);
    m_fileDate = date;
    return m_file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);
}

void TradeLogger::logInternal(const QString& category, const QString& message)
{
    QMutexLocker locker(&m_mutex);
    if (!ensureFileReady()) {
        return;
    }

    const QString ts = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
    QTextStream out(&m_file);
    out << ts << " [" << category << "] " << message << "\n";
    out.flush();
}

