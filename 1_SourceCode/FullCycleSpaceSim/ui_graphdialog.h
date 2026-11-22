/********************************************************************************
** Form generated from reading UI file 'graphdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GRAPHDIALOG_H
#define UI_GRAPHDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QScrollBar>
#include "qcustomplot.h"

QT_BEGIN_NAMESPACE

class Ui_graphDialog
{
public:
    QGridLayout *gridLayout;
    QCustomPlot *plot;
    QScrollBar *verticalScrollBar;
    QScrollBar *horizontalScrollBar;

    void setupUi(QDialog *graphDialog)
    {
        if (graphDialog->objectName().isEmpty())
            graphDialog->setObjectName(QString::fromUtf8("graphDialog"));
        graphDialog->resize(400, 300);
        gridLayout = new QGridLayout(graphDialog);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        plot = new QCustomPlot(graphDialog);
        plot->setObjectName(QString::fromUtf8("plot"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::MinimumExpanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(plot->sizePolicy().hasHeightForWidth());
        plot->setSizePolicy(sizePolicy);

        gridLayout->addWidget(plot, 0, 0, 1, 1);

        verticalScrollBar = new QScrollBar(graphDialog);
        verticalScrollBar->setObjectName(QString::fromUtf8("verticalScrollBar"));
        verticalScrollBar->setOrientation(Qt::Vertical);

        gridLayout->addWidget(verticalScrollBar, 0, 1, 1, 1);

        horizontalScrollBar = new QScrollBar(graphDialog);
        horizontalScrollBar->setObjectName(QString::fromUtf8("horizontalScrollBar"));
        horizontalScrollBar->setOrientation(Qt::Horizontal);

        gridLayout->addWidget(horizontalScrollBar, 1, 0, 1, 1);


        retranslateUi(graphDialog);

        QMetaObject::connectSlotsByName(graphDialog);
    } // setupUi

    void retranslateUi(QDialog *graphDialog)
    {
        graphDialog->setWindowTitle(QCoreApplication::translate("graphDialog", "Dialog", nullptr));
    } // retranslateUi

};

namespace Ui {
    class graphDialog: public Ui_graphDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GRAPHDIALOG_H
