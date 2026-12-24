#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include <QPointF>
#include <vector>

class CanvasWidget : public QWidget {
    Q_OBJECT

public:
    explicit CanvasWidget(QWidget *parent = nullptr);
    void setShowQuad(bool show);
    void setShowCubic(bool show);
    void setShowGeneral(bool show);
    void setShowDeCasteljau(bool show);
    void setParameterT(double t);
    void clearAll();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    std::vector<QPointF> points;
    bool showQuad = true;
    bool showCubic = true;
    bool showGeneral = true;
    bool showDeCasteljau = true;
    double paramT = 0.40;
    int draggedIndex = -1;

    QPointF evalDeCasteljau(const std::vector<QPointF> &ctrl, double t) const;
    std::vector<std::vector<QPointF>> getDeCasteljauLevels(const std::vector<QPointF> &ctrl, double t) const;
    int findPointAt(const QPointF &pos) const;
};

#endif
