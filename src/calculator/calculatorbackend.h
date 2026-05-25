#pragma once

#include <QObject>
#include <QString>

#include "logger/logger.h"

// Exposes calculator logic to QML via Q_INVOKABLE methods and a
// display Q_PROPERTY.  All button presses and results are forwarded
// to the Logger for persistent file-based logging.
class CalculatorBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString display READ display NOTIFY displayChanged)

public:
    explicit CalculatorBackend(Logger *logger, QObject *parent = nullptr);

    QString display() const;

    Q_INVOKABLE void pressDigit(const QString &digit);
    Q_INVOKABLE void pressDot();
    Q_INVOKABLE void pressOperator(const QString &op);
    Q_INVOKABLE void pressEquals();
    Q_INVOKABLE void pressClear();
    Q_INVOKABLE void pressNegate();
    Q_INVOKABLE void pressPercent();

signals:
    void displayChanged();

private:
    void        setDisplay(const QString &value);
    void        calculate();
    QString     formatNumber(double value) const;

    Logger     *m_logger;

    QString     m_display;
    double      m_operand     = 0.0;
    QString     m_pendingOp;
    bool        m_newInput    = true;
    bool        m_hasOperand  = false;
    bool        m_hasError    = false;
};
