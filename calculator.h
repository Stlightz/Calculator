#pragma once

#include <QObject>
#include <QString>
#include <QVector>
#include <QtQml/qqml.h>

class Calculator : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString display READ display NOTIFY displayChanged)
    Q_PROPERTY(QString sign    READ sign    NOTIFY signChanged)

public:
    explicit Calculator(QObject *parent = nullptr);

    QString display() const;
    QString sign()    const;

    Q_INVOKABLE void append(const QString &value);

signals:
    void displayChanged();
    void signChanged();

private:
    QString m_display { "0" };
    QString m_sign;

    // multi-operand accumulator
    QVector<double> m_numbers;
    QString         m_pendingOp;   // binary op waiting for second operand
    double          m_base { 0 };  // base for x^n
    bool            m_awaitExp { false };
    bool            m_clearOnNext { false };

    double applyBinary(double a, double b, const QString &op) const;
    void   reset();
};
