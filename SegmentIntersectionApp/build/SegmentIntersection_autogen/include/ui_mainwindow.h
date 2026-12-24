/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *mainLayout;
    QWidget *leftPanel;
    QVBoxLayout *leftLayout;
    QLabel *titleLabel;
    QLabel *taskLabel;
    QLabel *instrLabel;
    QPushButton *btnCalculate;
    QPushButton *btnClear;
    QCheckBox *onlineCheckbox;
    QLabel *resultLabel;
    QSpacerItem *verticalSpacer;
    QGraphicsView *view;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1000, 700);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        mainLayout = new QHBoxLayout(centralwidget);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        leftPanel = new QWidget(centralwidget);
        leftPanel->setObjectName(QString::fromUtf8("leftPanel"));
        leftPanel->setMinimumSize(QSize(350, 0));
        leftPanel->setMaximumSize(QSize(350, 16777215));
        leftPanel->setStyleSheet(QString::fromUtf8("background-color: #f4f4f4; color: #000000;"));
        leftLayout = new QVBoxLayout(leftPanel);
        leftLayout->setObjectName(QString::fromUtf8("leftLayout"));
        titleLabel = new QLabel(leftPanel);
        titleLabel->setObjectName(QString::fromUtf8("titleLabel"));
        QFont font;
        font.setPointSize(16);
        font.setBold(true);
        font.setWeight(75);
        titleLabel->setFont(font);
        titleLabel->setStyleSheet(QString::fromUtf8("color: #222222;"));

        leftLayout->addWidget(titleLabel);

        taskLabel = new QLabel(leftPanel);
        taskLabel->setObjectName(QString::fromUtf8("taskLabel"));
        QFont font1;
        font1.setPointSize(12);
        font1.setBold(true);
        font1.setWeight(75);
        taskLabel->setFont(font1);
        taskLabel->setStyleSheet(QString::fromUtf8("color: #222222;"));

        leftLayout->addWidget(taskLabel);

        instrLabel = new QLabel(leftPanel);
        instrLabel->setObjectName(QString::fromUtf8("instrLabel"));
        QFont font2;
        font2.setPointSize(10);
        instrLabel->setFont(font2);
        instrLabel->setStyleSheet(QString::fromUtf8("color: #333333;"));
        instrLabel->setWordWrap(true);

        leftLayout->addWidget(instrLabel);

        btnCalculate = new QPushButton(leftPanel);
        btnCalculate->setObjectName(QString::fromUtf8("btnCalculate"));
        btnCalculate->setStyleSheet(QString::fromUtf8("padding: 8px; font-weight: bold; background-color: #e0e0e0; color: #000000; border: 1px solid #ccc; border-radius: 4px;"));

        leftLayout->addWidget(btnCalculate);

        btnClear = new QPushButton(leftPanel);
        btnClear->setObjectName(QString::fromUtf8("btnClear"));
        btnClear->setStyleSheet(QString::fromUtf8("padding: 8px; font-weight: bold; background-color: #f8d7da; color: #721c24; border: 1px solid #f5c6cb; border-radius: 4px;"));

        leftLayout->addWidget(btnClear);

        onlineCheckbox = new QCheckBox(leftPanel);
        onlineCheckbox->setObjectName(QString::fromUtf8("onlineCheckbox"));
        QFont font3;
        font3.setPointSize(11);
        font3.setBold(true);
        font3.setWeight(75);
        onlineCheckbox->setFont(font3);
        onlineCheckbox->setStyleSheet(QString::fromUtf8("color: #000000;"));
        onlineCheckbox->setChecked(true);

        leftLayout->addWidget(onlineCheckbox);

        resultLabel = new QLabel(leftPanel);
        resultLabel->setObjectName(QString::fromUtf8("resultLabel"));
        QFont font4;
        font4.setPointSize(11);
        resultLabel->setFont(font4);
        resultLabel->setStyleSheet(QString::fromUtf8("font-size: 14px; color: #333; padding: 5px;"));
        resultLabel->setWordWrap(true);

        leftLayout->addWidget(resultLabel);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        leftLayout->addItem(verticalSpacer);


        mainLayout->addWidget(leftPanel);

        view = new QGraphicsView(centralwidget);
        view->setObjectName(QString::fromUtf8("view"));

        mainLayout->addWidget(view);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\237\320\265\321\200\320\265\321\201\320\265\321\207\320\265\320\275\320\270\320\265 \320\264\320\262\321\203\321\205 \320\276\321\202\321\200\320\265\320\267\320\272\320\276\320\262", nullptr));
        titleLabel->setText(QCoreApplication::translate("MainWindow", "\320\237\320\265\321\200\320\265\321\201\320\265\321\207\320\265\320\275\320\270\320\265 \320\264\320\262\321\203\321\205 \320\276\321\202\321\200\320\265\320\267\320\272\320\276\320\262", nullptr));
        taskLabel->setText(QCoreApplication::translate("MainWindow", "\320\247\321\202\320\276 \321\201\320\264\320\265\320\273\320\260\321\202\321\214", nullptr));
        instrLabel->setText(QCoreApplication::translate("MainWindow", "<ul><li>\320\247\320\265\321\202\321\213\321\200\320\265 \320\272\320\273\320\270\320\272\320\260 \342\200\224 \320\276\321\202\321\200\320\265\320\267\320\272\320\270 AB \320\270 CD</li><li>\320\232\320\275\320\276\320\277\320\272\320\260 \302\253\320\240\320\260\321\201\321\201\321\207\320\270\321\202\320\260\321\202\321\214\302\273 \342\200\224 \321\202\320\276\321\207\320\272\320\260 \320\277\320\265\321\200\320\265\321\201\320\265\321\207\320\265\320\275\320\270\321\217</li><li>\320\223\320\260\320\273\320\276\321\207\320\272\320\260 \342\200\224 \320\277\320\265\321\200\320\265\321\201\321\207\320\265\321\202 \320\277\321\200\320\270 \320\277\320\265\321\200\320\265\321\202\320\260\321\201\320\272\320\270\320\262\320\260\320\275\320\270\320\270</li><li>\320\236\321\201\320\276\320\261\321\213\320\265 \321\201\320\273\321\203\321\207\320\260\320\270: \320\277\320\260\321\200\320\260\320\273\320\273\320\265\320\273\321\214\320\275\321\213\320\265, \320\275\320\260 \320\276\320\264\320\275\320\276\320\271 \320"
                        "\277\321\200\321\217\320\274\320\276\320\271 (\320\275\320\260\320\273\320\276\320\266\320\265\320\275\320\270\320\265), \320\272\320\260\321\201\320\260\320\275\320\270\320\265 \320\272\320\276\320\275\321\206\320\276\320\274</li></ul>", nullptr));
        btnCalculate->setText(QCoreApplication::translate("MainWindow", "\320\240\320\260\321\201\321\201\321\207\320\270\321\202\320\260\321\202\321\214", nullptr));
        btnClear->setText(QCoreApplication::translate("MainWindow", "\320\236\321\207\320\270\321\201\321\202\320\270\321\202\321\214", nullptr));
        onlineCheckbox->setText(QCoreApplication::translate("MainWindow", "\320\236\320\275\320\273\320\260\320\271\320\275-\320\277\320\265\321\200\320\265\321\201\321\207\320\265\321\202", nullptr));
        resultLabel->setText(QCoreApplication::translate("MainWindow", "\320\240\320\265\320\267\321\203\320\273\321\214\321\202\320\260\321\202: \320\276\320\266\320\270\320\264\320\260\320\275\320\270\320\265...", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
