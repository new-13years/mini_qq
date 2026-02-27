/********************************************************************************
** Form generated from reading UI file 'showgroupmember.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SHOWGROUPMEMBER_H
#define UI_SHOWGROUPMEMBER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ShowGroupmember
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QGridLayout *gridLayout;
    QWidget *widget;

    void setupUi(QWidget *ShowGroupmember)
    {
        if (ShowGroupmember->objectName().isEmpty())
            ShowGroupmember->setObjectName("ShowGroupmember");
        ShowGroupmember->resize(360, 410);
        ShowGroupmember->setMinimumSize(QSize(360, 410));
        ShowGroupmember->setMaximumSize(QSize(360, 410));
        ShowGroupmember->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        verticalLayout = new QVBoxLayout(ShowGroupmember);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(ShowGroupmember);
        label->setObjectName("label");
        label->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"font: 12pt \"Microsoft YaHei UI\";\n"
"background-color: rgba(255, 255, 255, 0);"));

        verticalLayout->addWidget(label);

        scrollArea = new QScrollArea(ShowGroupmember);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setStyleSheet(QString::fromUtf8("border: none;\n"
"background-color: rgba(255, 255, 255, 0);"));
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 348, 378));
        gridLayout = new QGridLayout(scrollAreaWidgetContents);
        gridLayout->setSpacing(0);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setContentsMargins(0, 0, 0, 0);
        widget = new QWidget(scrollAreaWidgetContents);
        widget->setObjectName("widget");

        gridLayout->addWidget(widget, 0, 0, 1, 1);

        scrollArea->setWidget(scrollAreaWidgetContents);

        verticalLayout->addWidget(scrollArea);


        retranslateUi(ShowGroupmember);

        QMetaObject::connectSlotsByName(ShowGroupmember);
    } // setupUi

    void retranslateUi(QWidget *ShowGroupmember)
    {
        ShowGroupmember->setWindowTitle(QCoreApplication::translate("ShowGroupmember", "Form", nullptr));
        label->setText(QCoreApplication::translate("ShowGroupmember", "\347\276\244\350\201\212\346\210\220\345\221\230", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ShowGroupmember: public Ui_ShowGroupmember {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SHOWGROUPMEMBER_H
