#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_chkAutoRotate_toggled(bool checked) {
    ui->globe->setAutoRotate(checked);
}

void MainWindow::on_chkGrid_toggled(bool checked) {
    ui->globe->setShowGrid(checked);
}

void MainWindow::on_btnReset_clicked() {
    ui->globe->resetView();
}
