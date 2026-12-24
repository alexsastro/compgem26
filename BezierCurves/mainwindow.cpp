#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_chkQuad_toggled(bool checked) {
    ui->canvas->setShowQuad(checked);
}

void MainWindow::on_chkCubic_toggled(bool checked) {
    ui->canvas->setShowCubic(checked);
}

void MainWindow::on_chkGeneral_toggled(bool checked) {
    ui->canvas->setShowGeneral(checked);
}

void MainWindow::on_chkDeCasteljau_toggled(bool checked) {
    ui->canvas->setShowDeCasteljau(checked);
}

void MainWindow::on_sliderT_valueChanged(int value) {
    double t = value / 100.0;
    ui->lblT->setText(QString("t = %1").arg(t, 0, 'f', 2));
    ui->canvas->setParameterT(t);
}

void MainWindow::on_btnClear_clicked() {
    ui->canvas->clearAll();
}
