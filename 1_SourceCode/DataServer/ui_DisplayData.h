/********************************************************************************
** Form generated from reading UI file 'DisplayData.ui'
**
** Created by: Qt User Interface Compiler version 6.8.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DISPLAYDATA_H
#define UI_DISPLAYDATA_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DisplayData
{
public:
    QGridLayout *gridLayout_2;
    QWidget *widget;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *labelAlgorithmName;
    QLineEdit *lineEditAlgorithmName;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnSave;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_3;
    QTableWidget *tableWidgetInput;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_4;
    QTableWidget *tableWidgetOutput;

    void setupUi(QWidget *DisplayData)
    {
        if (DisplayData->objectName().isEmpty())
            DisplayData->setObjectName("DisplayData");
        DisplayData->resize(584, 464);
        gridLayout_2 = new QGridLayout(DisplayData);
        gridLayout_2->setObjectName("gridLayout_2");
        widget = new QWidget(DisplayData);
        widget->setObjectName("widget");
        gridLayout = new QGridLayout(widget);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        labelAlgorithmName = new QLabel(widget);
        labelAlgorithmName->setObjectName("labelAlgorithmName");

        horizontalLayout->addWidget(labelAlgorithmName);

        lineEditAlgorithmName = new QLineEdit(widget);
        lineEditAlgorithmName->setObjectName("lineEditAlgorithmName");

        horizontalLayout->addWidget(lineEditAlgorithmName);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btnSave = new QPushButton(widget);
        btnSave->setObjectName("btnSave");

        horizontalLayout->addWidget(btnSave);


        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);

        groupBox = new QGroupBox(widget);
        groupBox->setObjectName("groupBox");
        gridLayout_3 = new QGridLayout(groupBox);
        gridLayout_3->setObjectName("gridLayout_3");
        tableWidgetInput = new QTableWidget(groupBox);
        tableWidgetInput->setObjectName("tableWidgetInput");

        gridLayout_3->addWidget(tableWidgetInput, 0, 0, 1, 1);


        gridLayout->addWidget(groupBox, 1, 0, 1, 1);

        groupBox_2 = new QGroupBox(widget);
        groupBox_2->setObjectName("groupBox_2");
        gridLayout_4 = new QGridLayout(groupBox_2);
        gridLayout_4->setObjectName("gridLayout_4");
        tableWidgetOutput = new QTableWidget(groupBox_2);
        tableWidgetOutput->setObjectName("tableWidgetOutput");

        gridLayout_4->addWidget(tableWidgetOutput, 0, 0, 1, 1);


        gridLayout->addWidget(groupBox_2, 2, 0, 1, 1);


        gridLayout_2->addWidget(widget, 0, 0, 1, 1);


        retranslateUi(DisplayData);

        QMetaObject::connectSlotsByName(DisplayData);
    } // setupUi

    void retranslateUi(QWidget *DisplayData)
    {
        DisplayData->setWindowTitle(QCoreApplication::translate("DisplayData", "Form", nullptr));
        labelAlgorithmName->setText(QCoreApplication::translate("DisplayData", "\347\256\227\346\263\225\345\220\215\347\247\260\357\274\232", nullptr));
        btnSave->setText(QCoreApplication::translate("DisplayData", "\345\255\230\345\202\250", nullptr));
        groupBox->setTitle(QCoreApplication::translate("DisplayData", "\347\256\227\346\263\225\350\276\223\345\205\245", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("DisplayData", "\347\256\227\346\263\225\350\276\223\345\207\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DisplayData: public Ui_DisplayData {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DISPLAYDATA_H
