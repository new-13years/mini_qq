/********************************************************************************
** Form generated from reading UI file 'addgroup.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDGROUP_H
#define UI_ADDGROUP_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Addgroup
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QLineEdit *lineEdit;
    QWidget *widget;
    QGridLayout *gridLayout;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QGridLayout *gridLayout_2;
    QWidget *widget_2;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QPushButton *pushButton;
    QPushButton *pushButton_2;

    void setupUi(QWidget *Addgroup)
    {
        if (Addgroup->objectName().isEmpty())
            Addgroup->setObjectName("Addgroup");
        Addgroup->resize(360, 410);
        Addgroup->setMinimumSize(QSize(360, 410));
        Addgroup->setMaximumSize(QSize(360, 410));
        verticalLayout = new QVBoxLayout(Addgroup);
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(Addgroup);
        label->setObjectName("label");
        label->setStyleSheet(QString::fromUtf8("font: 12pt \"Microsoft YaHei UI\";\n"
"color: rgb(0, 0, 0);"));

        verticalLayout->addWidget(label);

        lineEdit = new QLineEdit(Addgroup);
        lineEdit->setObjectName("lineEdit");
        lineEdit->setMinimumSize(QSize(200, 25));
        lineEdit->setMaximumSize(QSize(1000, 25));
        lineEdit->setStyleSheet(QString::fromUtf8("border-radius:4px;\n"
"background-color: rgba(180, 180, 180,100);"));

        verticalLayout->addWidget(lineEdit);

        widget = new QWidget(Addgroup);
        widget->setObjectName("widget");
        gridLayout = new QGridLayout(widget);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setHorizontalSpacing(0);
        gridLayout->setContentsMargins(0, 0, 0, 0);
        scrollArea = new QScrollArea(widget);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setStyleSheet(QString::fromUtf8("border: none;\n"
"background-color: rgba(255, 255, 255, 0);"));
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 348, 327));
        gridLayout_2 = new QGridLayout(scrollAreaWidgetContents);
        gridLayout_2->setSpacing(0);
        gridLayout_2->setObjectName("gridLayout_2");
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        widget_2 = new QWidget(scrollAreaWidgetContents);
        widget_2->setObjectName("widget_2");

        gridLayout_2->addWidget(widget_2, 0, 0, 1, 1);

        scrollArea->setWidget(scrollAreaWidgetContents);

        gridLayout->addWidget(scrollArea, 0, 0, 1, 1);


        verticalLayout->addWidget(widget);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        pushButton = new QPushButton(Addgroup);
        pushButton->setObjectName("pushButton");

        horizontalLayout->addWidget(pushButton);

        pushButton_2 = new QPushButton(Addgroup);
        pushButton_2->setObjectName("pushButton_2");

        horizontalLayout->addWidget(pushButton_2);


        verticalLayout->addLayout(horizontalLayout);

        verticalLayout->setStretch(2, 11);
        verticalLayout->setStretch(3, 1);

        retranslateUi(Addgroup);

        QMetaObject::connectSlotsByName(Addgroup);
    } // setupUi

    void retranslateUi(QWidget *Addgroup)
    {
        Addgroup->setWindowTitle(QCoreApplication::translate("Addgroup", "Form", nullptr));
        label->setText(QCoreApplication::translate("Addgroup", "\351\200\211\346\213\251\347\276\244\346\210\220\345\221\230", nullptr));
        lineEdit->setText(QString());
        lineEdit->setPlaceholderText(QCoreApplication::translate("Addgroup", "\347\276\244\350\201\212\345\220\215\347\247\260", nullptr));
        pushButton->setText(QCoreApplication::translate("Addgroup", "\347\241\256\345\256\232", nullptr));
        pushButton_2->setText(QCoreApplication::translate("Addgroup", "\345\217\226\346\266\210", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Addgroup: public Ui_Addgroup {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDGROUP_H
