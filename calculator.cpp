#include "calculator.h"
#include <cmath>
#include <stdexcept>

Calculator::Calculator(QObject *parent) : QObject(parent) {}

QString Calculator::display() const { return m_display; }
QString Calculator::sign()    const { return m_sign;    }



double Calculator::applyBinary(double a, double b, const QString &op) const
{
    if (op == "+")  return a + b;
    if (op == "−")  return a - b;
    if (op == "×")  return a * b;
    if (op == "÷") {
        if (b == 0) throw std::domain_error("div/0");
        return a / b;
    }
    // legacy ASCII fallback
    if (op == "-")  return a - b;
    if (op == "*")  return a * b;
    if (op == "/") {
        if (b == 0) throw std::domain_error("div/0");
        return a / b;
    }
    return b;
}

void Calculator::reset()
{
    m_display      = "0";
    m_sign         = "";
    m_pendingOp    = "";
    m_numbers.clear();
    m_awaitExp     = false;
    m_clearOnNext  = false;
    m_base         = 0;
}


static QString fmt(double v)
{
    if (std::isinf(v)) return "Error";
    if (std::isnan(v)) return "Error";
    QString s = QString::number(v, 'g', 10);
    return s;
}

void Calculator::append(const QString &value)
{
    if (value == "C") {
        reset();
        emit displayChanged();
        emit signChanged();
        return;
    }

    auto unary = [&](auto fn, const QString &label) {
        double x = m_display.toDouble();
        double r = fn(x);
        m_sign    = label + "(" + m_display + ")";
        m_display = fmt(r);
        m_clearOnNext = true;
    };

    if (value == "√") {
        if (m_display.toDouble() < 0) { m_display = "Error"; }
        else unary([](double x){ return std::sqrt(x); }, "√");
        emit displayChanged(); emit signChanged(); return;
    }
    if (value == "x²") {
        unary([](double x){ return x * x; }, "sqr");
        emit displayChanged(); emit signChanged(); return;
    }
    if (value == "n!") {
        long long n = static_cast<long long>(m_display.toDouble());
        if (n < 0 || n > 20) { m_display = "Error"; }
        else {
            long long f = 1;
            for (long long i = 2; i <= n; ++i) f *= i;
            m_sign    = m_display + "!";
            m_display = QString::number(f);
            m_clearOnNext = true;
        }
        emit displayChanged(); emit signChanged(); return;
    }
    if (value == "ln") {
        if (m_display.toDouble() <= 0) { m_display = "Error"; }
        else unary([](double x){ return std::log10(x); }, "log");
        emit displayChanged(); emit signChanged(); return;
    }
    if (value == "%") {

        if (!m_numbers.isEmpty() && !m_pendingOp.isEmpty()) {
            double pct = m_numbers.last() * m_display.toDouble() / 100.0;
            m_display = fmt(pct);
        } else {
            m_display = fmt(m_display.toDouble() / 100.0);
        }
        m_clearOnNext = true;
        emit displayChanged(); emit signChanged(); return;
    }


    if (value == "(" || value == ")") {
        m_sign += value;
        emit signChanged(); return;
    }


    if (value == "xⁿ") {
        m_base     = m_display.toDouble();
        m_awaitExp = true;
        m_sign     = fmt(m_base) + "^";
        m_clearOnNext = true;
        emit displayChanged(); emit signChanged(); return;
    }

    const QStringList binaryOps = { "+", "−", "×", "÷", "-", "*", "/" };
    if (binaryOps.contains(value)) {

        if (!m_numbers.isEmpty() && !m_pendingOp.isEmpty()) {
            double res = applyBinary(m_numbers.last(), m_display.toDouble(), m_pendingOp);
            m_numbers.clear();
            m_numbers.append(res);
            m_display = fmt(res);
        } else {
            m_numbers.append(m_display.toDouble());
        }
        m_pendingOp   = value;
        m_sign        = fmt(m_numbers.last()) + " " + value;
        m_clearOnNext = true;
        emit displayChanged(); emit signChanged(); return;
    }


    if (value == "=") {
        // x^n mode
        if (m_awaitExp) {
            double exp = m_display.toDouble();
            double res = std::pow(m_base, exp);
            m_sign    = fmt(m_base) + "^" + fmt(exp);
            m_display = fmt(res);
            m_awaitExp    = false;
            m_clearOnNext = true;
            emit displayChanged(); emit signChanged(); return;
        }
        // normal binary
        if (!m_numbers.isEmpty() && !m_pendingOp.isEmpty()) {
            double b = m_display.toDouble();
            try {
                double res = applyBinary(m_numbers.last(), b, m_pendingOp);
                m_sign    = fmt(m_numbers.last()) + " " + m_pendingOp + " " + fmt(b);
                m_display = fmt(res);
            } catch (...) {
                m_display = "Error";
            }
            m_numbers.clear();
            m_pendingOp   = "";
            m_clearOnNext = true;
        }
        emit displayChanged(); emit signChanged(); return;
    }

    if (m_clearOnNext) {
        m_display     = "";
        m_clearOnNext = false;
    }

    if (value == ".") {
        if (!m_display.contains('.'))
            m_display += (m_display.isEmpty() ? "0." : ".");
    } else {
        if (m_display == "0")
            m_display = value;
        else
            m_display += value;
    }

    emit displayChanged();
    emit signChanged();
}
