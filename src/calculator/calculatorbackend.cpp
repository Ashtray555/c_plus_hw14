#include "calculatorbackend.h"

#include <QtMath>
#include <cmath>

// ---------------------------------------------------------------------------
CalculatorBackend::CalculatorBackend(Logger *logger, QObject *parent)
    : QObject(parent)
    , m_logger(logger)
    , m_display("0")
{}

// ---------------------------------------------------------------------------
// Property accessor
// ---------------------------------------------------------------------------
QString CalculatorBackend::display() const
{
    return m_display;
}

void CalculatorBackend::setDisplay(const QString &value)
{
    if (m_display != value) {
        m_display = value;
        emit displayChanged();
    }
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
QString CalculatorBackend::formatNumber(double value) const
{
    if (std::isinf(value) || std::isnan(value))
        return QStringLiteral("Error");

    // Show as integer when there is no fractional part and value fits
    if (value == std::floor(value) && std::abs(value) < 1e15)
        return QString::number(static_cast<long long>(value));

    return QString::number(value, 'g', 10);
}

void CalculatorBackend::calculate()
{
    if (m_pendingOp.isEmpty())
        return;

    const double rhs = m_display.toDouble();
    double result = 0.0;

    if (m_pendingOp == "+") {
        result = m_operand + rhs;
    } else if (m_pendingOp == "-") {
        result = m_operand - rhs;
    } else if (m_pendingOp == "*") {
        result = m_operand * rhs;
    } else if (m_pendingOp == "/") {
        if (qFuzzyIsNull(rhs)) {
            setDisplay(QStringLiteral("Error"));
            m_logger->log("Result: Error — division by zero");
            m_hasError = true;
            m_newInput = true;
            return;
        }
        result = m_operand / rhs;
    } else {
        return;
    }

    const QString resultStr = formatNumber(result);
    m_logger->log(QString("Calculated: %1 %2 %3 = %4")
                      .arg(m_operand)
                      .arg(m_pendingOp)
                      .arg(rhs)
                      .arg(resultStr));

    setDisplay(resultStr);
    m_newInput = true;
}

// ---------------------------------------------------------------------------
// Invokable slots (called from QML)
// ---------------------------------------------------------------------------
void CalculatorBackend::pressDigit(const QString &digit)
{
    m_logger->log("Button pressed: " + digit);

    if (m_hasError)
        pressClear();

    if (m_newInput) {
        setDisplay(digit);
        m_newInput = false;
    } else {
        if (m_display.length() >= 15)
            return;                      // guard against overflow
        if (m_display == "0")
            setDisplay(digit);
        else
            setDisplay(m_display + digit);
    }
}

void CalculatorBackend::pressDot()
{
    m_logger->log("Button pressed: .");

    if (m_hasError)
        pressClear();

    if (m_newInput) {
        setDisplay(QStringLiteral("0."));
        m_newInput = false;
        return;
    }
    if (!m_display.contains('.'))
        setDisplay(m_display + '.');
}

void CalculatorBackend::pressOperator(const QString &op)
{
    m_logger->log("Button pressed: " + op);

    if (m_hasError)
        return;

    // Chain calculation: 5 + 3 × → computes 8 first
    if (m_hasOperand && !m_newInput) {
        calculate();
        if (m_hasError)
            return;
    }

    m_operand    = m_display.toDouble();
    m_pendingOp  = op;
    m_hasOperand = true;
    m_newInput   = true;
}

void CalculatorBackend::pressEquals()
{
    m_logger->log("Button pressed: =");

    if (m_hasError)
        return;

    if (m_hasOperand) {
        calculate();
        m_hasOperand = false;
        m_pendingOp.clear();
        m_newInput = true;
    }
}

void CalculatorBackend::pressClear()
{
    m_logger->log("Button pressed: C");

    setDisplay(QStringLiteral("0"));
    m_operand    = 0.0;
    m_pendingOp.clear();
    m_newInput   = true;
    m_hasOperand = false;
    m_hasError   = false;
}

void CalculatorBackend::pressNegate()
{
    m_logger->log("Button pressed: \u00B1");

    if (m_hasError || m_display == "0")
        return;

    const double value = -m_display.toDouble();
    setDisplay(formatNumber(value));
}

void CalculatorBackend::pressPercent()
{
    m_logger->log("Button pressed: %");

    if (m_hasError)
        return;

    double value = m_display.toDouble();
    // iOS-style: if an operand is pending, compute percentage of that operand
    value = m_hasOperand ? (m_operand * value / 100.0) : (value / 100.0);
    setDisplay(formatNumber(value));
    m_newInput = true;
}
