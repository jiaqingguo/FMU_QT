/********************************************************************************
** Form generated from reading UI file 'DataServer.ui'
**
** Created by: Qt User Interface Compiler version 6.8.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DATASERVER_H
#define UI_DATASERVER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DataServer
{
public:
    QGridLayout *gridLayout;
    QTabWidget *tabWidget;
    QWidget *tab;
    QWidget *tab_2;

    void setupUi(QWidget *DataServer)
    {
        if (DataServer->objectName().isEmpty())
            DataServer->setObjectName("DataServer");
        DataServer->resize(752, 600);
        gridLayout = new QGridLayout(DataServer);
        gridLayout->setObjectName("gridLayout");
        tabWidget = new QTabWidget(DataServer);
        tabWidget->setObjectName("tabWidget");
        tab = new QWidget();
        tab->setObjectName("tab");
        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName("tab_2");
        tabWidget->addTab(tab_2, QString());

        gridLayout->addWidget(tabWidget, 0, 0, 1, 1);


        retranslateUi(DataServer);

        QMetaObject::connectSlotsByName(DataServer);
    } // setupUi

    void retranslateUi(QWidget *DataServer)
    {
        DataServer->setWindowTitle(QCoreApplication::translate("DataServer", "DataServer", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("DataServer", "Tab 1", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("DataServer", "Tab 2", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DataServer: public Ui_DataServer {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DATASERVER_H
