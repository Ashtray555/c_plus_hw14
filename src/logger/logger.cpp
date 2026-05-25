#include "logger.h"

#include <QDateTime>
#include <QMutexLocker>
#include <QTextStream>
#include <QDebug>

Logger::Logger(const QString &filePath)
    : m_file(filePath)
{
    if (!m_file.open(QIODevice::Append | QIODevice::Text)) {
        qWarning() << "[Logger] Cannot open log file:" << filePath;
        return;
    }

    QTextStream stream(&m_file);
    stream.setEncoding(QStringConverter::Utf8);
    stream << "\n=== Session started: "
           << QDateTime::currentDateTime().toString(Qt::ISODate)
           << " ===\n";
}

Logger::~Logger()
{
    if (m_file.isOpen()) {
        QTextStream stream(&m_file);
        stream.setEncoding(QStringConverter::Utf8);
        stream << "=== Session ended:   "
               << QDateTime::currentDateTime().toString(Qt::ISODate)
               << " ===\n";
        m_file.close();
    }
}

void Logger::log(const QString &message)
{
    QMutexLocker locker(&m_mutex);
    if (!m_file.isOpen())
        return;

    QTextStream stream(&m_file);
    stream.setEncoding(QStringConverter::Utf8);
    stream << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz")
           << "  |  " << message << "\n";
}
