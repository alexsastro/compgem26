#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include <QPointF>
#include <vector>

enum class PointState {
    None,
    Inside,
    Outside,
    OnBoundary
};

enum class AppStage {
    DrawingVertices,
    WaitingForP,
    InteractiveP
};

class CanvasWidget : public QWidget {
    Q_OBJECT

public:
    explicit CanvasWidget(QWidget *parent = nullptr);
    void finishPolygon();
    void clearAll();
    void setTolerance(double eps);

signals:
    void hintChanged(const QString &text);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    std::vector<QPointF> rawPoints;
    std::vector<QPointF> hull;
    QPointF pointP;
    bool hasP = false;
    PointState pState = PointState::None;
    AppStage stage = AppStage::DrawingVertices;
    double tolerance = 5.0;

    int draggedVertex = -1;
    bool draggingP = false;

    void recomputeHull();
    void evaluatePointP();
    double crossProduct(const QPointF &o, const QPointF &a, const QPointF &b) const;
    double distToSegment(const QPointF &p, const QPointF &a, const QPointF &b) const;
    int findVertexAt(const QPointF &pos) const;
    void emitHint();
};

#endif
