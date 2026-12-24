#include "MainWindow.h"
#include "ui_mainwindow.h"
#include "TurnScene.h"
#include <QMessageBox>
#include <QPainter>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    m_scene = new TurnScene(this);
    ui->view->setScene(m_scene);
    ui->view->setRenderHint(QPainter::Antialiasing);
    ui->view->setViewportUpdateMode(QGraphicsView::FullViewportUpdate);

    connect(ui->btn1, &QPushButton::clicked, this, [this]() { checkAnswer(1); });
    connect(ui->btnNeg1, &QPushButton::clicked, this, [this]() { checkAnswer(-1); });
    connect(ui->btn0, &QPushButton::clicked, this, [this]() { checkAnswer(0); });
    connect(ui->btnClear, &QPushButton::clicked, m_scene, &TurnScene::clearScene);
    connect(ui->onlineCheckbox, &QCheckBox::stateChanged, this, &MainWindow::toggleOnline);

    connect(m_scene, &TurnScene::resultUpdated, this, &MainWindow::updateResultLabel);
    connect(m_scene, &TurnScene::answerChecked, this, &MainWindow::showAnswerResult);
    connect(m_scene, &TurnScene::sceneCleared, this, &MainWindow::onSceneCleared);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::checkAnswer(int ans) {
    m_scene->setExpectedAnswer(ans);
    m_scene->updateGeometry();
}

void MainWindow::toggleOnline(int state) {
    m_scene->setOnlineMode(state == Qt::Checked);
    if (m_scene->onlineMode()) {
        m_scene->updateGeometry();
    }
}

void MainWindow::updateResultLabel(int result, const QColor &color) {
    ui->resultLabel->setText(QString("Результат: %1").arg(result));
    ui->resultLabel->setStyleSheet(QString("font-size: 16px; color: %1; font-weight: bold; padding: 5px;").arg(color.name()));
}

void MainWindow::showAnswerResult(bool correct, int expected, int actual) {
    if (correct) {
        QMessageBox::information(this, "Верно!", "Правильный ответ!");
    } else {
        QMessageBox::warning(this, "Неверно", QString("Ожидалось %1, получено %2").arg(expected).arg(actual));
    }
}

void MainWindow::onSceneCleared() {
    ui->resultLabel->setText("Результат: ожидание...");
    ui->resultLabel->setStyleSheet("font-size: 16px; color: #666; padding: 5px;");
}
