/********************************************************************************
** Form generated from reading UI file 'prompt.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PROMPT_H
#define UI_PROMPT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Prompt
{
public:
    QGridLayout *gridLayout;
    QLabel *label;

    void setupUi(QWidget *Prompt)
    {
        if (Prompt->objectName().isEmpty())
            Prompt->setObjectName("Prompt");
        Prompt->resize(240, 80);
        gridLayout = new QGridLayout(Prompt);
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(Prompt);
        label->setObjectName("label");
        label->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"font: 10pt \"Microsoft YaHei UI\";"));
        label->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label, 0, 0, 1, 1);


        retranslateUi(Prompt);

        QMetaObject::connectSlotsByName(Prompt);
    } // setupUi

    void retranslateUi(QWidget *Prompt)
    {
        Prompt->setWindowTitle(QCoreApplication::translate("Prompt", "Form", nullptr));
        label->setText(QCoreApplication::translate("Prompt", "\346\234\211\346\267\273\345\212\240\345\245\275\345\217\213\347\224\263\350\257\267", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Prompt: public Ui_Prompt {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PROMPT_H
