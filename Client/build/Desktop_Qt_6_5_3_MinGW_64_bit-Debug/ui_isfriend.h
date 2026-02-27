/********************************************************************************
** Form generated from reading UI file 'isfriend.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ISFRIEND_H
#define UI_ISFRIEND_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_IsFriend
{
public:
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;

    void setupUi(QWidget *IsFriend)
    {
        if (IsFriend->objectName().isEmpty())
            IsFriend->setObjectName("IsFriend");
        IsFriend->resize(400, 80);
        horizontalLayout = new QHBoxLayout(IsFriend);
        horizontalLayout->setObjectName("horizontalLayout");
        label = new QLabel(IsFriend);
        label->setObjectName("label");
        label->setMinimumSize(QSize(50, 50));
        label->setMaximumSize(QSize(50, 50));
        label->setStyleSheet(QString::fromUtf8("background-color: rgba(255, 255, 255, 0);"));

        horizontalLayout->addWidget(label);

        label_2 = new QLabel(IsFriend);
        label_2->setObjectName("label_2");
        label_2->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"background-color: rgba(255, 255, 255, 0);"));

        horizontalLayout->addWidget(label_2);

        label_3 = new QLabel(IsFriend);
        label_3->setObjectName("label_3");
        label_3->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);\n"
"font: 10pt \"Microsoft YaHei UI\";\n"
"background-color: rgba(255, 255, 255, 0);"));
        label_3->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(label_3);


        retranslateUi(IsFriend);

        QMetaObject::connectSlotsByName(IsFriend);
    } // setupUi

    void retranslateUi(QWidget *IsFriend)
    {
        IsFriend->setWindowTitle(QCoreApplication::translate("IsFriend", "Form", nullptr));
        label->setText(QString());
        label_2->setText(QString());
        label_3->setText(QCoreApplication::translate("IsFriend", "\345\267\262\346\210\220\344\270\272\345\245\275\345\217\213", nullptr));
    } // retranslateUi

};

namespace Ui {
    class IsFriend: public Ui_IsFriend {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ISFRIEND_H
