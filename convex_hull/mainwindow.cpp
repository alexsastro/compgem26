#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "graphicsview.h"
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    view = new GraphicsView(this);
    QVBoxLayout *layout = new QVBoxLayout(ui->graphicsFrame);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(view);

    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::onBuildClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onBuildClicked()
{
    view->buildHull();
}
