#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    connect(ui->canvas, &CanvasWidget::hintChanged, this, &MainWindow::updateHintLabel);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_btnBuildHull_clicked() {
    ui->canvas->finishPolygon();
}

void MainWindow::on_btnClear_clicked() {
    ui->canvas->clearAll();
}

void MainWindow::on_spinEps_valueChanged(double val) {
    ui->canvas->setTolerance(val);
}

void MainWindow::updateHintLabel(const QString &text) {
    ui->lblHint->setText(text);
}
