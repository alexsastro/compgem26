#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_btnTriangulate_clicked() {
    ui->canvas->buildTriangulation();
}

void MainWindow::on_btnClear_clicked() {
    ui->canvas->clearAll();
}

void MainWindow::on_chkCircles_toggled(bool checked) {
    ui->canvas->setShowCircles(checked);
}
