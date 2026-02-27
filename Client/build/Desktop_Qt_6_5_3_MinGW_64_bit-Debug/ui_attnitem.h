/********************************************************************************
** Form generated from reading UI file 'attnitem.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ATTNITEM_H
#define UI_ATTNITEM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AttnItem
{
public:
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLabel *label_2;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton;
    QPushButton *pushButton_2;

    void setupUi(QWidget *AttnItem)
    {
        if (AttnItem->objectName().isEmpty())
            AttnItem->setObjectName("AttnItem");
        AttnItem->resize(400, 80);
        horizontalLayout = new QHBoxLayout(AttnItem);
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(AttnItem);
        label->setObjectName("label");
        label->setMinimumSize(QSize(50, 50));
        label->setMaximumSize(QSize(50, 50));
        label->setStyleSheet(QString::fromUtf8("background-color: rgba(255, 255, 255, 0);"));

        horizontalLayout->addWidget(label);

        label_2 = new QLabel(AttnItem);
        label_2->setObjectName("label_2");
        label_2->setStyleSheet(QString::fromUtf8("background-color: rgba(255, 255, 255, 0);\n"
"color: rgb(0, 0, 0);"));

        horizontalLayout->addWidget(label_2);

        horizontalSpacer = new QSpacerItem(181, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        pushButton = new QPushButton(AttnItem);
        pushButton->setObjectName("pushButton");
        pushButton->setMinimumSize(QSize(40, 20));
        pushButton->setMaximumSize(QSize(40, 20));
        pushButton->setStyleSheet(QString::fromUtf8("border-radius:3px;\n"
"background-color: rgb(85, 170, 255);\n"
"color: rgb(0, 0, 0);"));

        horizontalLayout->addWidget(pushButton);

        pushButton_2 = new QPushButton(AttnItem);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setMinimumSize(QSize(40, 20));
        pushButton_2->setMaximumSize(QSize(40, 20));
        pushButton_2->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"background-color: rgb(204, 0, 0);\n"
"border-radius:3px;"));

        horizontalLayout->addWidget(pushButton_2);


        retranslateUi(AttnItem);

        QMetaObject::connectSlotsByName(AttnItem);
    } // setupUi

    void retranslateUi(QWidget *AttnItem)
    {
        AttnItem->setWindowTitle(QCoreApplication::translate("AttnItem", "Form", nullptr));
        label->setText(QString());
        label_2->setText(QCoreApplication::translate("AttnItem", "11111111111", nullptr));
        pushButton->setText(QCoreApplication::translate("AttnItem", "\345\220\214\346\204\217", nullptr));
        pushButton_2->setText(QCoreApplication::translate("AttnItem", "\344\270\215\345\220\214\346\204\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AttnItem: public Ui_AttnItem {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ATTNITEM_H
