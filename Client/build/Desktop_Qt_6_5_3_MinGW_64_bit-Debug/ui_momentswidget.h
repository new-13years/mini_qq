/********************************************************************************
** Form generated from reading UI file 'momentswidget.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MOMENTSWIDGET_H
#define UI_MOMENTSWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MomentsWidget
{
public:

    void setupUi(QWidget *MomentsWidget)
    {
        if (MomentsWidget->objectName().isEmpty())
            MomentsWidget->setObjectName("MomentsWidget");
        MomentsWidget->resize(800, 600);

        retranslateUi(MomentsWidget);

        QMetaObject::connectSlotsByName(MomentsWidget);
    } // setupUi

    void retranslateUi(QWidget *MomentsWidget)
    {
        MomentsWidget->setWindowTitle(QCoreApplication::translate("MomentsWidget", "\345\212\250\346\200\201", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MomentsWidget: public Ui_MomentsWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MOMENTSWIDGET_H
