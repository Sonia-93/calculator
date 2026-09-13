#include "calculator.h"
#include <QVBoxLayout>

Calculator::Calculator(QWidget *parent)
    : QWidget(parent), operand1(0), waitingForOperand(false)
{
    setWindowTitle("Calculator");
    setFixedSize(320, 520);
    setStyleSheet("QWidget { background-color: #1e1e2e; }");

    expressionLabel = new QLabel("");
    expressionLabel->setAlignment(Qt::AlignRight | Qt::AlignBottom);
    expressionLabel->setFixedHeight(28);
    expressionLabel->setStyleSheet(
        "QLabel { background-color: transparent; color: #6c7086; padding: 0 12px; }"
    );
    QFont ef = expressionLabel->font();
    ef.setPointSize(11);
    expressionLabel->setFont(ef);

    display = new QLineEdit("0");
    display->setAlignment(Qt::AlignRight);
    display->setReadOnly(true);
    display->setFixedHeight(70);
    display->setStyleSheet(
        "QLineEdit { background-color: transparent; color: #cdd6f4; border: none; padding: 0 12px; }"
    );
    QFont f = display->font();
    f.setPointSize(26);
    display->setFont(f);

    QWidget *displayBox = new QWidget;
    displayBox->setStyleSheet("QWidget { background-color: #2a2a3e; border-radius: 8px; }");
    QVBoxLayout *dl = new QVBoxLayout(displayBox);
    dl->setContentsMargins(0, 6, 0, 0);
    dl->setSpacing(0);
    dl->addWidget(expressionLabel);
    dl->addWidget(display);

    QGridLayout *grid = new QGridLayout;
    grid->setSpacing(8);
    grid->setContentsMargins(12, 12, 12, 12);

    grid->addWidget(displayBox, 0, 0, 1, 4);
    grid->addWidget(createButton("C", SLOT(onClearClicked()), "clear"), 1, 0, 1, 4);

    const QString labels[3][4] = {
        {"7", "8", "9", "/"},
        {"4", "5", "6", "*"},
        {"1", "2", "3", "-"},
    };
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 4; ++c) {
            bool isOp = (c == 3);
            const char *slot = isOp ? SLOT(onOperatorClicked()) : SLOT(onDigitClicked());
            grid->addWidget(createButton(labels[r][c], slot, isOp ? "op" : "digit"), r + 2, c);
        }

    grid->addWidget(createButton("0", SLOT(onDigitClicked()),    "digit"),  5, 0);
    grid->addWidget(createButton(".", SLOT(onDigitClicked()),    "digit"),  5, 1);
    grid->addWidget(createButton("=", SLOT(onEqualsClicked()),   "equals"), 5, 2);
    grid->addWidget(createButton("+", SLOT(onOperatorClicked()), "op"),     5, 3);

    setLayout(grid);
}

QPushButton *Calculator::createButton(const QString &text, const char *slot, const QString &type)
{
    QPushButton *btn = new QPushButton(text);
    btn->setFixedHeight(62);
    QFont f = btn->font();
    f.setPointSize(15);
    btn->setFont(f);

    QString s;
    if (type == "op")
        s = "QPushButton{background:#f38ba8;color:#1e1e2e;border-radius:8px}"
            "QPushButton:hover{background:#f7a8b8}QPushButton:pressed{background:#e07090}";
    else if (type == "equals")
        s = "QPushButton{background:#a6e3a1;color:#1e1e2e;border-radius:8px}"
            "QPushButton:hover{background:#bef0b9}QPushButton:pressed{background:#89d084}";
    else if (type == "clear")
        s = "QPushButton{background:#fab387;color:#1e1e2e;border-radius:8px}"
            "QPushButton:hover{background:#fcc8a0}QPushButton:pressed{background:#e09060}";
    else
        s = "QPushButton{background:#313244;color:#cdd6f4;border-radius:8px}"
            "QPushButton:hover{background:#45475a}QPushButton:pressed{background:#585b70}";

    btn->setStyleSheet(s);
    connect(btn, SIGNAL(clicked()), this, slot);
    return btn;
}

void Calculator::onDigitClicked()
{
    QPushButton *btn = qobject_cast<QPushButton *>(sender());
    QString digit = btn->text();

    if (waitingForOperand) {
        display->setText(digit == "." ? "0." : digit);
        waitingForOperand = false;
    } else {
        QString cur = display->text();
        if (digit == "." && cur.contains(".")) return;
        display->setText(cur == "0" && digit != "." ? digit : cur + digit);
    }
}

void Calculator::onOperatorClicked()
{
    QPushButton *btn = qobject_cast<QPushButton *>(sender());
    if (!currentOperator.isEmpty() && !waitingForOperand)
        onEqualsClicked();

    operand1 = display->text().toDouble();
    currentOperator = btn->text();
    waitingForOperand = true;

    expressionStr = display->text() + "  " + currentOperator;
    expressionLabel->setText(expressionStr);
}

void Calculator::onEqualsClicked()
{
    if (currentOperator.isEmpty()) return;

    double op2 = display->text().toDouble();
    double result = 0;

    if      (currentOperator == "+") result = operand1 + op2;
    else if (currentOperator == "-") result = operand1 - op2;
    else if (currentOperator == "*") result = operand1 * op2;
    else if (currentOperator == "/") {
        if (op2 == 0) { display->setText("Error"); expressionLabel->setText(""); currentOperator.clear(); return; }
        result = operand1 / op2;
    }

    expressionLabel->setText(expressionStr + "  " + display->text() + "  =");

    display->setText(result == (long long)result
        ? QString::number((long long)result)
        : QString::number(result, 'g', 10));

    currentOperator.clear();
    waitingForOperand = true;
}

void Calculator::onClearClicked()
{
    display->setText("0");
    expressionLabel->setText("");
    expressionStr.clear();
    operand1 = 0;
    currentOperator.clear();
    waitingForOperand = false;
}
