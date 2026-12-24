                                                                                 
                                                      
  
                                                        
  
                                                                                
                                                                                 

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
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
    QPushButton *btnFinish;
    QRadioButton *rbIntersect;
    QRadioButton *rbUnion;
    QRadioButton *rbDiff;
    QPushButton *btnClear;
    QSpacerItem *horizontalSpacer;
    QLabel *lblStage;
    CanvasWidget *canvas;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(980, 680);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        btnFinish = new QPushButton(centralwidget);
        btnFinish->setObjectName(QString::fromUtf8("btnFinish"));

        horizontalLayout->addWidget(btnFinish);

        rbIntersect = new QRadioButton(centralwidget);
        rbIntersect->setObjectName(QString::fromUtf8("rbIntersect"));
        rbIntersect->setChecked(true);

        horizontalLayout->addWidget(rbIntersect);

        rbUnion = new QRadioButton(centralwidget);
        rbUnion->setObjectName(QString::fromUtf8("rbUnion"));

        horizontalLayout->addWidget(rbUnion);

        rbDiff = new QRadioButton(centralwidget);
        rbDiff->setObjectName(QString::fromUtf8("rbDiff"));

        horizontalLayout->addWidget(rbDiff);

        btnClear = new QPushButton(centralwidget);
        btnClear->setObjectName(QString::fromUtf8("btnClear"));

        horizontalLayout->addWidget(btnClear);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        lblStage = new QLabel(centralwidget);
        lblStage->setObjectName(QString::fromUtf8("lblStage"));

        horizontalLayout->addWidget(lblStage);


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
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\236\320\277\320\265\321\200\320\260\321\206\320\270\320\270 \320\275\320\260\320\264 \320\262\321\213\320\277\321\203\320\272\320\273\321\213\320\274\320\270 \320\274\320\275\320\276\320\263\320\276\321\203\320\263\320\276\320\273\321\214\320\275\320\270\320\272\320\260\320\274\320\270 (A \342\210\251 B, A \342\210\252 B, A \\ B)", nullptr));
        btnFinish->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\274\320\272\320\275\321\203\321\202\321\214 \320\276\320\261\320\276\320\273\320\276\321\207\320\272\321\203 (A \342\206\222 B)", nullptr));
        rbIntersect->setText(QCoreApplication::translate("MainWindow", "A \342\210\251 B (\320\237\320\265\321\200\320\265\321\201\320\265\321\207\320\265\320\275\320\270\320\265)", nullptr));
        rbUnion->setText(QCoreApplication::translate("MainWindow", "A \342\210\252 B (\320\236\320\261\321\212\320\265\320\264\320\270\320\275\320\265\320\275\320\270\320\265)", nullptr));
        rbDiff->setText(QCoreApplication::translate("MainWindow", "A \\ B (\320\240\320\260\320\267\320\275\320\276\321\201\321\202\321\214)", nullptr));
        btnClear->setText(QCoreApplication::translate("MainWindow", "\320\236\321\207\320\270\321\201\321\202\320\270\321\202\321\214", nullptr));
        lblStage->setText(QCoreApplication::translate("MainWindow", "\320\255\321\202\320\260\320\277: \320\262\320\262\320\276\320\264 \321\202\320\276\321\207\320\265\320\272 A (\320\264\320\262\320\276\320\271\320\275\320\276\320\271 \320\272\320\273\320\270\320\272 \342\200\224 \320\267\320\260\320\262\320\265\321\200\321\210\320\270\321\202\321\214)", nullptr));
    }                 

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
}                

QT_END_NAMESPACE

#endif                   
