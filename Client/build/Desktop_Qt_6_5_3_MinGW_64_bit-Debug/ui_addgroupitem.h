/********************************************************************************
** Form generated from reading UI file 'addgroupitem.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDGROUPITEM_H
#define UI_ADDGROUPITEM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Addgroupitem
{
public:
    QHBoxLayout *horizontalLayout;
    QRadioButton *radioButton;
    QLabel *label;
    QLabel *label_2;

    void setupUi(QWidget *Addgroupitem)
    {
        if (Addgroupitem->objectName().isEmpty())
            Addgroupitem->setObjectName("Addgroupitem");
        Addgroupitem->resize(400, 70);
        horizontalLayout = new QHBoxLayout(Addgroupitem);
        horizontalLayout->setObjectName("horizontalLayout");
        radioButton = new QRadioButton(Addgroupitem);
        radioButton->setObjectName("radioButton");
        radioButton->setMinimumSize(QSize(25, 25));
        radioButton->setMaximumSize(QSize(25, 25));
        radioButton->setIconSize(QSize(20, 20));

        horizontalLayout->addWidget(radioButton);

        label = new QLabel(Addgroupitem);
        label->setObjectName("label");
        label->setMinimumSize(QSize(30, 30));
        label->setMaximumSize(QSize(30, 30));

        horizontalLayout->addWidget(label);

        label_2 = new QLabel(Addgroupitem);
        label_2->setObjectName("label_2");

        horizontalLayout->addWidget(label_2);

        horizontalLayout->setStretch(0, 1);
        horizontalLayout->setStretch(1, 2);
        horizontalLayout->setStretch(2, 19);

        retranslateUi(Addgroupitem);

        QMetaObject::connectSlotsByName(Addgroupitem);
    } // setupUi

    void retranslateUi(QWidget *Addgroupitem)
    {
        Addgroupitem->setWindowTitle(QCoreApplication::translate("Addgroupitem", "Form", nullptr));
        radioButton->setText(QString());
        label->setText(QString());
        label_2->setText(QCoreApplication::translate("Addgroupitem", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Addgroupitem: public Ui_Addgroupitem {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDGROUPITEM_H
