#pragma once

#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QGridLayout>

class Calculator : public QWidget {
    Q_OBJECT

public:
    explicit Calculator(QWidget *parent = nullptr);

private slots:
    void onDigitClicked();
    void onOperatorClicked();
    void onEqualsClicked();
    void onClearClicked();

private:
    QLabel    *expressionLabel;
    QLineEdit *display;

    double  operand1;
    QString currentOperator;
    bool    waitingForOperand;
    QString expressionStr;

    QPushButton *createButton(const QString &text, const char *slot, const QString &type = "digit");
};
