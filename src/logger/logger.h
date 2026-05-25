#pragma once

#include <QFile>
#include <QMutex>
#include <QString>

// Thread-safe file logger.
// Appends timestamped entries to a plain-text log file.
class Logger
{
public:
    explicit Logger(const QString &filePath);
    ~Logger();

    void log(const QString &message);

private:
    QFile   m_file;
    QMutex  m_mutex;
};
