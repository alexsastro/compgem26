#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnFinish_clicked();
    void on_btnClear_clicked();
    void on_rbIntersect_toggled(bool checked);
    void on_rbUnion_toggled(bool checked);
    void on_rbDiff_toggled(bool checked);
    void updateStageLabel(const QString &text);

private:
    Ui::MainWindow *ui;
};

#endif
