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
    void on_chkQuad_toggled(bool checked);
    void on_chkCubic_toggled(bool checked);
    void on_chkGeneral_toggled(bool checked);
    void on_chkDeCasteljau_toggled(bool checked);
    void on_sliderT_valueChanged(int value);
    void on_btnClear_clicked();

private:
    Ui::MainWindow *ui;
};

#endif
