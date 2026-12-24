                                                                                 
                                                      
  
                                                        
  
                                                                                
                                                                                 

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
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
    QPushButton *btnTriangulate;
    QCheckBox *chkCircles;
    QPushButton *btnClear;
    QSpacerItem *horizontalSpacer;
    QLabel *lblStatus;
    CanvasWidget *canvas;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(900, 650);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        btnTriangulate = new QPushButton(centralwidget);
        btnTriangulate->setObjectName(QString::fromUtf8("btnTriangulate"));

        horizontalLayout->addWidget(btnTriangulate);

        chkCircles = new QCheckBox(centralwidget);
        chkCircles->setObjectName(QString::fromUtf8("chkCircles"));
        chkCircles->setChecked(true);

        horizontalLayout->addWidget(chkCircles);

        btnClear = new QPushButton(centralwidget);
        btnClear->setObjectName(QString::fromUtf8("btnClear"));

        horizontalLayout->addWidget(btnClear);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        lblStatus = new QLabel(centralwidget);
        lblStatus->setObjectName(QString::fromUtf8("lblStatus"));

        horizontalLayout->addWidget(lblStatus);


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
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\242\321\200\320\270\320\260\320\275\320\263\321\203\320\273\321\217\321\206\320\270\321\217 \320\224\320\265\320\273\320\276\320\275\320\265", nullptr));
        btnTriangulate->setText(QCoreApplication::translate("MainWindow", "\320\242\321\200\320\270\320\260\320\275\320\263\321\203\320\273\321\217\321\206\320\270\321\217", nullptr));
        chkCircles->setText(QCoreApplication::translate("MainWindow", "\320\236\320\277\320\270\321\201\320\260\320\275\320\275\321\213\320\265 \320\276\320\272\321\200\321\203\320\266\320\275\320\276\321\201\321\202\320\270", nullptr));
        btnClear->setText(QCoreApplication::translate("MainWindow", "\320\236\321\207\320\270\321\201\321\202\320\270\321\202\321\214", nullptr));
        lblStatus->setText(QCoreApplication::translate("MainWindow", "\320\233\320\232\320\234 \342\200\224 \320\264\320\276\320\261\320\260\320\262\320\270\321\202\321\214/\320\277\320\265\321\200\320\265\321\202\320\260\321\211\320\270\321\202\321\214 | \320\237\320\232\320\234 \342\200\224 \321\203\320\264\320\260\320\273\320\270\321\202\321\214", nullptr));
    }                 

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
}                

QT_END_NAMESPACE

#endif                   
