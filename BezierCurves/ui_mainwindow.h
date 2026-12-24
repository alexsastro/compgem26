                                                                                 
                                                      
  
                                                        
  
                                                                                
                                                                                 

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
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
    QCheckBox *chkQuad;
    QCheckBox *chkCubic;
    QCheckBox *chkGeneral;
    QCheckBox *chkDeCasteljau;
    QLabel *lblT;
    QSlider *sliderT;
    QPushButton *btnClear;
    CanvasWidget *canvas;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(960, 680);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        chkQuad = new QCheckBox(centralwidget);
        chkQuad->setObjectName(QString::fromUtf8("chkQuad"));
        chkQuad->setChecked(true);

        horizontalLayout->addWidget(chkQuad);

        chkCubic = new QCheckBox(centralwidget);
        chkCubic->setObjectName(QString::fromUtf8("chkCubic"));
        chkCubic->setChecked(true);

        horizontalLayout->addWidget(chkCubic);

        chkGeneral = new QCheckBox(centralwidget);
        chkGeneral->setObjectName(QString::fromUtf8("chkGeneral"));
        chkGeneral->setChecked(true);

        horizontalLayout->addWidget(chkGeneral);

        chkDeCasteljau = new QCheckBox(centralwidget);
        chkDeCasteljau->setObjectName(QString::fromUtf8("chkDeCasteljau"));
        chkDeCasteljau->setChecked(true);

        horizontalLayout->addWidget(chkDeCasteljau);

        lblT = new QLabel(centralwidget);
        lblT->setObjectName(QString::fromUtf8("lblT"));

        horizontalLayout->addWidget(lblT);

        sliderT = new QSlider(centralwidget);
        sliderT->setObjectName(QString::fromUtf8("sliderT"));
        sliderT->setMaximum(100);
        sliderT->setValue(40);
        sliderT->setOrientation(Qt::Horizontal);

        horizontalLayout->addWidget(sliderT);

        btnClear = new QPushButton(centralwidget);
        btnClear->setObjectName(QString::fromUtf8("btnClear"));

        horizontalLayout->addWidget(btnClear);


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
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\232\321\200\320\270\320\262\321\213\320\265 \320\221\320\265\320\267\321\214\320\265 \320\270 \320\260\320\273\320\263\320\276\321\200\320\270\321\202\320\274 \320\264\320\265 \320\232\320\260\321\201\321\202\320\265\320\273\321\214\320\266\320\276", nullptr));
        chkQuad->setText(QCoreApplication::translate("MainWindow", "\320\232\320\262\320\260\320\264\321\200\320\260\321\202\320\270\321\207\320\275\320\260\321\217", nullptr));
        chkCubic->setText(QCoreApplication::translate("MainWindow", "\320\232\321\203\320\261\320\270\321\207\320\265\321\201\320\272\320\260\321\217", nullptr));
        chkGeneral->setText(QCoreApplication::translate("MainWindow", "\320\241\321\202\320\265\320\277\320\265\320\275\320\270 n", nullptr));
        chkDeCasteljau->setText(QCoreApplication::translate("MainWindow", "\320\224\320\265 \320\232\320\260\321\201\321\202\320\265\320\273\321\214\320\266\320\276", nullptr));
        lblT->setText(QCoreApplication::translate("MainWindow", "t = 0.40", nullptr));
        btnClear->setText(QCoreApplication::translate("MainWindow", "\320\236\321\207\320\270\321\201\321\202\320\270\321\202\321\214", nullptr));
    }                 

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
}                

QT_END_NAMESPACE

#endif                   
