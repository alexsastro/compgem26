#pragma once
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class TurnScene;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void checkAnswer(int ans);
    void toggleOnline(int state);
    void updateResultLabel(int result, const QColor &color);
    void showAnswerResult(bool correct, int expected, int actual);
    void onSceneCleared();
private:
    Ui::MainWindow *ui;
    TurnScene *m_scene;
};
