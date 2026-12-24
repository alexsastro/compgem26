                                                                                 
                                                      
  
                                                        
  
                                                                                
                                                                                 

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDoubleSpinBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "canvaswidget.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnBuildHull;
    QLabel *lblEps;
    QDoubleSpinBox *spinEps;
    QPushButton *btnClear;
    QSpacerItem *horizontalSpacer;
    QLabel *lblHint;
    CanvasWidget *canvas;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(920, 650);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        btnBuildHull = new QPushButton(centralwidget);
        btnBuildHull->setObjectName(QString::fromUtf8("btnBuildHull"));

        horizontalLayout->addWidget(btnBuildHull);

        lblEps = new QLabel(centralwidget);
        lblEps->setObjectName(QString::fromUtf8("lblEps"));

        horizontalLayout->addWidget(lblEps);

        spinEps = new QDoubleSpinBox(centralwidget);
        spinEps->setObjectName(QString::fromUtf8("spinEps"));
        spinEps->setMinimum(0.500000000000000);
        spinEps->setMaximum(25.000000000000000);
        spinEps->setSingleStep(0.500000000000000);
        spinEps->setValue(5.000000000000000);

        horizontalLayout->addWidget(spinEps);

        btnClear = new QPushButton(centralwidget);
        btnClear->setObjectName(QString::fromUtf8("btnClear"));

        horizontalLayout->addWidget(btnClear);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        lblHint = new QLabel(centralwidget);
        lblHint->setObjectName(QString::fromUtf8("lblHint"));

        horizontalLayout->addWidget(lblHint);


        verticalLayout->addLayout(horizontalLayout);

        canvas = new CanvasWidget(centralwidget);
        canvas->setObjectName(QString::fromUtf8("canvas"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(canvas->sizePolicy().hasHeightForWidth());
        canvas->setSizePolicy(sizePolicy);

        verticalLayout->addWidget(canvas);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    }           

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\242\320\276\321\207\320\272\320\260 \320\270 \320\262\321\213\320\277\321\203\320\272\320\273\321\213\320\271 \320\274\320\275\320\276\320\263\320\276\321\203\320\263\320\276\320\273\321\214\320\275\320\270\320\272", nullptr));
        btnBuildHull->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\321\201\321\202\321\200\320\276\320\270\321\202\321\214 \320\276\320\261\320\276\320\273\320\276\321\207\320\272\321\203", nullptr));
        lblEps->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\277\321\203\321\201\320\272 \320\263\321\200\320\260\320\275\320\270\321\206\321\213 (px):", nullptr));
        btnClear->setText(QCoreApplication::translate("MainWindow", "\320\236\321\207\320\270\321\201\321\202\320\270\321\202\321\214", nullptr));
        lblHint->setText(QCoreApplication::translate("MainWindow", "\320\255\321\202\320\260\320\277 1: \320\272\320\273\320\270\320\272\320\260\320\274\320\270 \320\267\320\260\320\264\320\260\320\271\321\202\320\265 \320\262\320\265\321\200\321\210\320\270\320\275\321\213 (\320\264\320\262\320\276\320\271\320\275\320\276\320\271 \320\272\320\273\320\270\320\272 \342\200\224 \320\276\320\261\320\276\320\273\320\276\321\207\320\272\320\260)", nullptr));
    }                 

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
}                

QT_END_NAMESPACE

#endif                   
