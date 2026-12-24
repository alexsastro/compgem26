                                                                                 
                                                      
  
                                                        
  
                                                                                
                                                                                 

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
#include "globewidget.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QCheckBox *chkAutoRotate;
    QCheckBox *chkGrid;
    QPushButton *btnReset;
    QSpacerItem *horizontalSpacer;
    QLabel *lblControls;
    GlobeWidget *globe;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(920, 700);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        chkAutoRotate = new QCheckBox(centralwidget);
        chkAutoRotate->setObjectName(QString::fromUtf8("chkAutoRotate"));
        chkAutoRotate->setChecked(true);

        horizontalLayout->addWidget(chkAutoRotate);

        chkGrid = new QCheckBox(centralwidget);
        chkGrid->setObjectName(QString::fromUtf8("chkGrid"));
        chkGrid->setChecked(true);

        horizontalLayout->addWidget(chkGrid);

        btnReset = new QPushButton(centralwidget);
        btnReset->setObjectName(QString::fromUtf8("btnReset"));

        horizontalLayout->addWidget(btnReset);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        lblControls = new QLabel(centralwidget);
        lblControls->setObjectName(QString::fromUtf8("lblControls"));

        horizontalLayout->addWidget(lblControls);


        verticalLayout->addLayout(horizontalLayout);

        globe = new GlobeWidget(centralwidget);
        globe->setObjectName(QString::fromUtf8("globe"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(globe->sizePolicy().hasHeightForWidth());
        globe->setSizePolicy(sizePolicy);

        verticalLayout->addWidget(globe);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    }           

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "3D-\320\263\320\273\320\276\320\261\321\203\321\201 (QPainter)", nullptr));
        chkAutoRotate->setText(QCoreApplication::translate("MainWindow", "\320\220\320\262\321\202\320\276-\320\262\321\200\320\260\321\211\320\265\320\275\320\270\320\265 (QTimer)", nullptr));
        chkGrid->setText(QCoreApplication::translate("MainWindow", "\320\241\320\265\321\202\320\272\320\260 \321\210\320\270\321\200\320\276\321\202/\320\264\320\276\320\273\320\263\320\276\321\202", nullptr));
        btnReset->setText(QCoreApplication::translate("MainWindow", "\320\241\320\261\321\200\320\276\321\201 \320\262\320\270\320\264\320\260", nullptr));
        lblControls->setText(QCoreApplication::translate("MainWindow", "\320\233\320\232\320\234 \342\200\224 \320\262\321\200\320\260\321\211\320\260\321\202\321\214 | \320\232\320\276\320\273\320\265\321\201\320\276 \342\200\224 \320\274\320\260\321\201\321\210\321\202\320\260\320\261", nullptr));
    }                 

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
}                

QT_END_NAMESPACE

#endif                   
