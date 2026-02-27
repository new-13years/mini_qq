/********************************************************************************
** Form generated from reading UI file 'friendsendfile.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_FRIENDSENDFILE_H
#define UI_FRIENDSENDFILE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_FriendSendfile
{
public:
    QGridLayout *gridLayout;
    QWidget *widget;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label;
    QVBoxLayout *verticalLayout;
    QLabel *label_2;
    QHBoxLayout *horizontalLayout;
    QLabel *label_3;
    QSpacerItem *horizontalSpacer;
    QLabel *label_4;
    QProgressBar *progressBar;

    void setupUi(QWidget *FriendSendfile)
    {
        if (FriendSendfile->objectName().isEmpty())
            FriendSendfile->setObjectName("FriendSendfile");
        FriendSendfile->resize(300, 100);
        FriendSendfile->setMinimumSize(QSize(300, 100));
        FriendSendfile->setMaximumSize(QSize(300, 100));
        gridLayout = new QGridLayout(FriendSendfile);
        gridLayout->setSpacing(0);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setContentsMargins(0, 0, 0, 0);
        widget = new QWidget(FriendSendfile);
        widget->setObjectName("widget");
        widget->setMinimumSize(QSize(300, 100));
        widget->setMaximumSize(QSize(300, 100));
        widget->setStyleSheet(QString::fromUtf8("border-radius:10px;\n"
"background-color: rgb(255, 255, 255);"));
        verticalLayout_2 = new QVBoxLayout(widget);
        verticalLayout_2->setObjectName("verticalLayout_2");
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        label = new QLabel(widget);
        label->setObjectName("label");
        label->setMinimumSize(QSize(50, 60));
        label->setMaximumSize(QSize(50, 60));
        label->setScaledContents(true);

        horizontalLayout_2->addWidget(label);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        label_2 = new QLabel(widget);
        label_2->setObjectName("label_2");
        label_2->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));

        verticalLayout->addWidget(label_2);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        label_3 = new QLabel(widget);
        label_3->setObjectName("label_3");
        label_3->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));

        horizontalLayout->addWidget(label_3);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        label_4 = new QLabel(widget);
        label_4->setObjectName("label_4");
        label_4->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 0);"));

        horizontalLayout->addWidget(label_4);


        verticalLayout->addLayout(horizontalLayout);


        horizontalLayout_2->addLayout(verticalLayout);


        verticalLayout_2->addLayout(horizontalLayout_2);

        progressBar = new QProgressBar(widget);
        progressBar->setObjectName("progressBar");
        progressBar->setMaximumSize(QSize(16777215, 3));
        progressBar->setValue(0);

        verticalLayout_2->addWidget(progressBar);


        gridLayout->addWidget(widget, 0, 0, 1, 1);


        retranslateUi(FriendSendfile);

        QMetaObject::connectSlotsByName(FriendSendfile);
    } // setupUi

    void retranslateUi(QWidget *FriendSendfile)
    {
        FriendSendfile->setWindowTitle(QCoreApplication::translate("FriendSendfile", "Form", nullptr));
        label->setText(QCoreApplication::translate("FriendSendfile", "TextLabel", nullptr));
        label_2->setText(QCoreApplication::translate("FriendSendfile", "TextLabel", nullptr));
        label_3->setText(QCoreApplication::translate("FriendSendfile", "TextLabel", nullptr));
        label_4->setText(QCoreApplication::translate("FriendSendfile", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class FriendSendfile: public Ui_FriendSendfile {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_FRIENDSENDFILE_H
