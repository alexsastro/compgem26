#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    connect(ui->canvas, &CanvasWidget::stageChanged, this, &MainWindow::updateStageLabel);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_btnFinish_clicked() {
    ui->canvas->advanceStage();
}

void MainWindow::on_btnClear_clicked() {
    ui->canvas->clearAll();
}

void MainWindow::on_rbIntersect_toggled(bool checked) {
    if (checked) ui->canvas->setOperation(BoolOp::Intersection);
}

void MainWindow::on_rbUnion_toggled(bool checked) {
    if (checked) ui->canvas->setOperation(BoolOp::Union);
}

void MainWindow::on_rbDiff_toggled(bool checked) {
    if (checked) ui->canvas->setOperation(BoolOp::Difference);
}

void MainWindow::updateStageLabel(const QString &text) {
    ui->lblStage->setText(text);
}
