/********************************************************************************
** Form generated from reading UI file 'momentitem.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MOMENTITEM_H
#define UI_MOMENTITEM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MomentItem
{
public:
    QVBoxLayout *verticalLayout;
    QHBoxLayout *topLayout;
    QLabel *userIconLabel;
    QVBoxLayout *userInfoLayout;
    QLabel *usernameLabel;
    QLabel *timeLabel;
    QSpacerItem *horizontalSpacer;
    QPushButton *deleteButton;
    QLabel *contentLabel;
    QLabel *imageCountLabel;
    QHBoxLayout *actionLayout;
    QPushButton *likeButton;
    QLabel *likeCountLabel;
    QPushButton *commentButton;
    QLabel *commentCountLabel;
    QSpacerItem *horizontalSpacer_2;

    void setupUi(QWidget *MomentItem)
    {
        if (MomentItem->objectName().isEmpty())
            MomentItem->setObjectName("MomentItem");
        MomentItem->resize(600, 200);
        verticalLayout = new QVBoxLayout(MomentItem);
        verticalLayout->setObjectName("verticalLayout");
        topLayout = new QHBoxLayout();
        topLayout->setObjectName("topLayout");
        userIconLabel = new QLabel(MomentItem);
        userIconLabel->setObjectName("userIconLabel");
        userIconLabel->setMinimumSize(QSize(50, 50));
        userIconLabel->setMaximumSize(QSize(50, 50));

        topLayout->addWidget(userIconLabel);

        userInfoLayout = new QVBoxLayout();
        userInfoLayout->setObjectName("userInfoLayout");
        usernameLabel = new QLabel(MomentItem);
        usernameLabel->setObjectName("usernameLabel");

        userInfoLayout->addWidget(usernameLabel);

        timeLabel = new QLabel(MomentItem);
        timeLabel->setObjectName("timeLabel");

        userInfoLayout->addWidget(timeLabel);


        topLayout->addLayout(userInfoLayout);

        horizontalSpacer = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        topLayout->addItem(horizontalSpacer);

        deleteButton = new QPushButton(MomentItem);
        deleteButton->setObjectName("deleteButton");

        topLayout->addWidget(deleteButton);


        verticalLayout->addLayout(topLayout);

        contentLabel = new QLabel(MomentItem);
        contentLabel->setObjectName("contentLabel");
        contentLabel->setWordWrap(true);

        verticalLayout->addWidget(contentLabel);

        imageCountLabel = new QLabel(MomentItem);
        imageCountLabel->setObjectName("imageCountLabel");

        verticalLayout->addWidget(imageCountLabel);

        actionLayout = new QHBoxLayout();
        actionLayout->setObjectName("actionLayout");
        likeButton = new QPushButton(MomentItem);
        likeButton->setObjectName("likeButton");

        actionLayout->addWidget(likeButton);

        likeCountLabel = new QLabel(MomentItem);
        likeCountLabel->setObjectName("likeCountLabel");

        actionLayout->addWidget(likeCountLabel);

        commentButton = new QPushButton(MomentItem);
        commentButton->setObjectName("commentButton");

        actionLayout->addWidget(commentButton);

        commentCountLabel = new QLabel(MomentItem);
        commentCountLabel->setObjectName("commentCountLabel");

        actionLayout->addWidget(commentCountLabel);

        horizontalSpacer_2 = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        actionLayout->addItem(horizontalSpacer_2);


        verticalLayout->addLayout(actionLayout);


        retranslateUi(MomentItem);

        QMetaObject::connectSlotsByName(MomentItem);
    } // setupUi

    void retranslateUi(QWidget *MomentItem)
    {
        usernameLabel->setText(QCoreApplication::translate("MomentItem", "\347\224\250\346\210\267\345\220\215", nullptr));
        timeLabel->setText(QCoreApplication::translate("MomentItem", "\346\227\266\351\227\264", nullptr));
        deleteButton->setText(QCoreApplication::translate("MomentItem", "\345\210\240\351\231\244", nullptr));
        contentLabel->setText(QCoreApplication::translate("MomentItem", "\345\212\250\346\200\201\345\206\205\345\256\271", nullptr));
        imageCountLabel->setText(QCoreApplication::translate("MomentItem", "[\345\233\276\347\211\207]", nullptr));
        likeButton->setText(QCoreApplication::translate("MomentItem", "\342\231\241", nullptr));
        likeCountLabel->setText(QCoreApplication::translate("MomentItem", "0", nullptr));
        commentButton->setText(QCoreApplication::translate("MomentItem", "\360\237\222\254", nullptr));
        commentCountLabel->setText(QCoreApplication::translate("MomentItem", "0", nullptr));
        (void)MomentItem;
    } // retranslateUi

};

namespace Ui {
    class MomentItem: public Ui_MomentItem {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MOMENTITEM_H
