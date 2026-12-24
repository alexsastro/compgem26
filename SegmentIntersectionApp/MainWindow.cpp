#include "MainWindow.h"
#include "ui_mainwindow.h"
#include "SegmentScene.h"
#include <QPainter>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    m_scene = new SegmentScene(this);
    ui->view->setScene(m_scene);
    ui->view->setRenderHint(QPainter::Antialiasing);
    ui->view->setViewportUpdateMode(QGraphicsView::FullViewportUpdate);

    connect(ui->btnCalculate, &QPushButton::clicked, this, [this]() { m_scene->updateGeometry(true); });
    connect(ui->btnClear, &QPushButton::clicked, m_scene, &SegmentScene::clearScene);
    connect(ui->onlineCheckbox, &QCheckBox::stateChanged, this, &MainWindow::toggleOnline);

    connect(m_scene, &SegmentScene::resultUpdated, this, &MainWindow::updateResultLabel);
    connect(m_scene, &SegmentScene::sceneCleared, this, &MainWindow::onSceneCleared);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::toggleOnline(int state) {
    m_scene->setOnlineMode(state == Qt::Checked);
    if (m_scene->onlineMode()) {
        m_scene->updateGeometry(true);
    }
}

void MainWindow::updateResultLabel(const QString &text, const QColor &color) {
    ui->resultLabel->setText(text);
    ui->resultLabel->setStyleSheet(QString("font-size: 14px; color: %1; font-weight: bold; padding: 5px;").arg(color.name()));
}

void MainWindow::onSceneCleared() {
    ui->resultLabel->setText("Результат: ожидание...");
    ui->resultLabel->setStyleSheet("font-size: 14px; color: #333; padding: 5px;");
}
