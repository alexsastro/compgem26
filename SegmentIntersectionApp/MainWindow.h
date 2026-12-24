#pragma once
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class SegmentScene;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void toggleOnline(int state);
    void updateResultLabel(const QString &text, const QColor &color);
    void onSceneCleared();
private:
    Ui::MainWindow *ui;
    SegmentScene *m_scene;
};
