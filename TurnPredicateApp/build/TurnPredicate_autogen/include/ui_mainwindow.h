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
    QHBoxLayout *btnLayout;
    QPushButton *btn1;
    QPushButton *btnNeg1;
    QPushButton *btn0;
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
        leftLayout = new QVBoxLayout(leftPanel);
        leftLayout->setObjectName(QString::fromUtf8("leftLayout"));
        titleLabel = new QLabel(leftPanel);
        titleLabel->setObjectName(QString::fromUtf8("titleLabel"));
        QFont font;
        font.setPointSize(16);
        font.setBold(true);
        font.setWeight(75);
        titleLabel->setFont(font);
        titleLabel->setStyleSheet(QString::fromUtf8("c\n"
"color: rgb(255, 255, 255);"));

        leftLayout->addWidget(titleLabel);

        taskLabel = new QLabel(leftPanel);
        taskLabel->setObjectName(QString::fromUtf8("taskLabel"));
        QFont font1;
        font1.setPointSize(12);
        font1.setBold(true);
        font1.setWeight(75);
        taskLabel->setFont(font1);

        leftLayout->addWidget(taskLabel);

        instrLabel = new QLabel(leftPanel);
        instrLabel->setObjectName(QString::fromUtf8("instrLabel"));
        QFont font2;
        font2.setPointSize(10);
        instrLabel->setFont(font2);
        instrLabel->setWordWrap(true);

        leftLayout->addWidget(instrLabel);

        btnLayout = new QHBoxLayout();
        btnLayout->setObjectName(QString::fromUtf8("btnLayout"));
        btn1 = new QPushButton(leftPanel);
        btn1->setObjectName(QString::fromUtf8("btn1"));
        btn1->setStyleSheet(QString::fromUtf8("padding: 8px; font-weight: bold; background-color: #e0e0e0; border: 1px solid #ccc; border-radius: 4px;\n"
"color: rgb(0, 0, 0);"));

        btnLayout->addWidget(btn1);

        btnNeg1 = new QPushButton(leftPanel);
        btnNeg1->setObjectName(QString::fromUtf8("btnNeg1"));
        btnNeg1->setStyleSheet(QString::fromUtf8("padding: 8px; font-weight: bold; background-color: #e0e0e0; border: 1px solid #ccc; border-radius: 4px;\n"
"color: rgb(0, 0, 0);"));

        btnLayout->addWidget(btnNeg1);

        btn0 = new QPushButton(leftPanel);
        btn0->setObjectName(QString::fromUtf8("btn0"));
        btn0->setStyleSheet(QString::fromUtf8("padding: 8px; font-weight: bold; background-color: #e0e0e0; border: 1px solid #ccc; border-radius: 4px;\n"
"color: rgb(0, 0, 0);"));

        btnLayout->addWidget(btn0);


        leftLayout->addLayout(btnLayout);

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
        onlineCheckbox->setChecked(true);

        leftLayout->addWidget(onlineCheckbox);

        resultLabel = new QLabel(leftPanel);
        resultLabel->setObjectName(QString::fromUtf8("resultLabel"));
        QFont font4;
        resultLabel->setFont(font4);
        resultLabel->setStyleSheet(QString::fromUtf8("font-size: 16px; color: #666; padding: 5px;"));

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
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\265\320\264\320\270\320\272\320\260\321\202 \320\277\320\276\320\262\320\276\321\200\320\276\321\202\320\260", nullptr));
        titleLabel->setText(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\265\320\264\320\270\320\272\320\260\321\202 \320\277\320\276\320\262\320\276\321\200\320\276\321\202\320\260", nullptr));
        taskLabel->setText(QCoreApplication::translate("MainWindow", "\320\247\321\202\320\276 \321\201\320\264\320\265\320\273\320\260\321\202\321\214", nullptr));
        instrLabel->setText(QCoreApplication::translate("MainWindow", "<html><head/><body><ul style=\"margin-top: 0px; margin-bottom: 0px; margin-left: 0px; margin-right: 0px; -qt-list-indent: 1;\"><li style=\" margin-top:0px; margin-bottom:12px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\">3 \320\272\320\273\320\270\320\272\320\260 - 2 \320\277\321\200\321\217\320\274\320\260\321\217 \320\270 1 \321\202\320\276\321\207\320\272\320\260</li></ul></body></html>", nullptr));
        btn1->setText(QCoreApplication::translate("MainWindow", "1 (\321\201\320\273\320\265\320\262\320\260)", nullptr));
        btnNeg1->setText(QCoreApplication::translate("MainWindow", "-1 (\321\201\320\277\321\200\320\260\320\262\320\260)", nullptr));
        btn0->setText(QCoreApplication::translate("MainWindow", "0 (\320\275\320\260 \320\277\321\200\321\217\320\274\320\276\320\271)", nullptr));
        btnClear->setText(QCoreApplication::translate("MainWindow", "\320\236\321\207\320\270\321\201\321\202\320\270\321\202\321\214", nullptr));
        onlineCheckbox->setText(QCoreApplication::translate("MainWindow", "\320\237\320\265\321\200\320\265\321\201\321\207\320\265\321\202", nullptr));
        resultLabel->setText(QCoreApplication::translate("MainWindow", "\320\240\320\265\320\267\321\203\320\273\321\214\321\202\320\260\321\202: \320\276\320\266\320\270\320\264\320\260\320\275\320\270\320\265...", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
