/********************************************************************************
** Form generated from reading UI file 'myinformation.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MYINFORMATION_H
#define UI_MYINFORMATION_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Myinformation
{
public:
    QVBoxLayout *verticalLayout;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QLabel *label;
    QSpacerItem *horizontalSpacer_2;
    QWidget *widget_2;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_2;
    QSpacerItem *horizontalSpacer_3;
    QPushButton *pushButton;
    QWidget *widget_3;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_3;
    QSpacerItem *horizontalSpacer_4;
    QLabel *label_5;
    QWidget *widget_4;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_4;
    QSpacerItem *horizontalSpacer_5;
    QLineEdit *lineEdit_2;
    QWidget *widget_5;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *pushButton_2;
    QSpacerItem *horizontalSpacer_6;
    QPushButton *pushButton_3;

    void setupUi(QWidget *Myinformation)
    {
        if (Myinformation->objectName().isEmpty())
            Myinformation->setObjectName("Myinformation");
        Myinformation->resize(355, 324);
        verticalLayout = new QVBoxLayout(Myinformation);
        verticalLayout->setObjectName("verticalLayout");
        widget = new QWidget(Myinformation);
        widget->setObjectName("widget");
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalSpacer = new QSpacerItem(135, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        label = new QLabel(widget);
        label->setObjectName("label");
        label->setStyleSheet(QString::fromUtf8("font: 12pt \"Microsoft YaHei UI\";\n"
"color: rgb(0, 0, 0);"));
        label->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(label);

        horizontalSpacer_2 = new QSpacerItem(134, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);


        verticalLayout->addWidget(widget);

        widget_2 = new QWidget(Myinformation);
        widget_2->setObjectName("widget_2");
        horizontalLayout_2 = new QHBoxLayout(widget_2);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label_2 = new QLabel(widget_2);
        label_2->setObjectName("label_2");
        label_2->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"font: 12pt \"Microsoft YaHei UI\";"));

        horizontalLayout_2->addWidget(label_2);

        horizontalSpacer_3 = new QSpacerItem(226, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_3);

        pushButton = new QPushButton(widget_2);
        pushButton->setObjectName("pushButton");
        pushButton->setMinimumSize(QSize(70, 70));
        pushButton->setMaximumSize(QSize(70, 70));
        pushButton->setStyleSheet(QString::fromUtf8("background-color: rgba(255, 255, 255, 0);"));
        pushButton->setIconSize(QSize(68, 68));

        horizontalLayout_2->addWidget(pushButton);


        verticalLayout->addWidget(widget_2);

        widget_3 = new QWidget(Myinformation);
        widget_3->setObjectName("widget_3");
        horizontalLayout_3 = new QHBoxLayout(widget_3);
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label_3 = new QLabel(widget_3);
        label_3->setObjectName("label_3");
        label_3->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"font: 12pt \"Microsoft YaHei UI\";"));

        horizontalLayout_3->addWidget(label_3);

        horizontalSpacer_4 = new QSpacerItem(259, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_4);

        label_5 = new QLabel(widget_3);
        label_5->setObjectName("label_5");
        label_5->setStyleSheet(QString::fromUtf8("background-color: rgba(255, 255, 255, 0);\n"
"color: rgb(0, 0, 0);\n"
"font: 12pt \"Microsoft YaHei UI\";"));
        label_5->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        horizontalLayout_3->addWidget(label_5);


        verticalLayout->addWidget(widget_3);

        widget_4 = new QWidget(Myinformation);
        widget_4->setObjectName("widget_4");
        horizontalLayout_4 = new QHBoxLayout(widget_4);
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        label_4 = new QLabel(widget_4);
        label_4->setObjectName("label_4");
        label_4->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"font: 12pt \"Microsoft YaHei UI\";"));

        horizontalLayout_4->addWidget(label_4);

        horizontalSpacer_5 = new QSpacerItem(143, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_5);

        lineEdit_2 = new QLineEdit(widget_4);
        lineEdit_2->setObjectName("lineEdit_2");
        lineEdit_2->setMinimumSize(QSize(160, 0));
        lineEdit_2->setMaximumSize(QSize(160, 16777215));
        lineEdit_2->setStyleSheet(QString::fromUtf8("background-color: rgba(255, 255, 255, 0);\n"
"color: rgb(0, 0, 0);\n"
"border: none;\n"
"font: 12pt \"Microsoft YaHei UI\";"));
        lineEdit_2->setAlignment(Qt::AlignRight|Qt::AlignTrailing|Qt::AlignVCenter);

        horizontalLayout_4->addWidget(lineEdit_2);


        verticalLayout->addWidget(widget_4);

        widget_5 = new QWidget(Myinformation);
        widget_5->setObjectName("widget_5");
        horizontalLayout_5 = new QHBoxLayout(widget_5);
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        pushButton_2 = new QPushButton(widget_5);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_5->addWidget(pushButton_2);

        horizontalSpacer_6 = new QSpacerItem(160, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_6);

        pushButton_3 = new QPushButton(widget_5);
        pushButton_3->setObjectName("pushButton_3");

        horizontalLayout_5->addWidget(pushButton_3);


        verticalLayout->addWidget(widget_5);


        retranslateUi(Myinformation);

        QMetaObject::connectSlotsByName(Myinformation);
    } // setupUi

    void retranslateUi(QWidget *Myinformation)
    {
        Myinformation->setWindowTitle(QCoreApplication::translate("Myinformation", "Form", nullptr));
        label->setText(QCoreApplication::translate("Myinformation", "\347\274\226\350\276\221\350\265\204\346\226\231", nullptr));
        label_2->setText(QCoreApplication::translate("Myinformation", "\345\244\264\345\203\217", nullptr));
        pushButton->setText(QString());
        label_3->setText(QCoreApplication::translate("Myinformation", "id", nullptr));
        label_5->setText(QCoreApplication::translate("Myinformation", "1111111", nullptr));
        label_4->setText(QCoreApplication::translate("Myinformation", "\346\230\265\347\247\260", nullptr));
        lineEdit_2->setText(QCoreApplication::translate("Myinformation", "111", nullptr));
        pushButton_2->setText(QCoreApplication::translate("Myinformation", "\347\241\256\345\256\232", nullptr));
        pushButton_3->setText(QCoreApplication::translate("Myinformation", "\345\217\226\346\266\210", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Myinformation: public Ui_Myinformation {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MYINFORMATION_H
