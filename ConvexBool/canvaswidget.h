#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include <QPointF>
#include <QPolygonF>
#include <QPainterPath>
#include <vector>

enum class BoolOp {
    Intersection,
    Union,
    Difference
};

enum class InputStage {
    DrawingA,
    DrawingB,
    Done
};

class CanvasWidget : public QWidget {
    Q_OBJECT

public:
    explicit CanvasWidget(QWidget *parent = nullptr);
    void advanceStage();
    void clearAll();
    void setOperation(BoolOp op);

signals:
    void stageChanged(const QString &text);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    std::vector<QPointF> pointsA;
    std::vector<QPointF> pointsB;
    QPolygonF hullA;
    QPolygonF hullB;
    QPainterPath resultPath;

    InputStage stage = InputStage::DrawingA;
    BoolOp currentOp = BoolOp::Intersection;

    int draggedPoly = 0;
    int draggedIndex = -1;

    QPolygonF computeConvexHull(const std::vector<QPointF> &pts) const;
    double crossProduct(const QPointF &o, const QPointF &a, const QPointF &b) const;
    void recomputeAll();
    int findPointAt(const std::vector<QPointF> &pts, const QPointF &pos) const;
    void emitStageStatus();
};

#endif
