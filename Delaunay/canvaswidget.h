#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include <QPointF>
#include <QColor>
#include <vector>

struct Edge {
    int u, v;
    bool operator==(const Edge &other) const {
        return (u == other.u && v == other.v) || (u == other.v && v == other.u);
    }
};

struct Triangle {
    int a, b, c;
    QPointF center;
    double radiusSq;
    double radius;
    bool validCircle = false;
    QColor color;
};

class CanvasWidget : public QWidget {
    Q_OBJECT

public:
    explicit CanvasWidget(QWidget *parent = nullptr);
    void buildTriangulation();
    void clearAll();
    void setShowCircles(bool show);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    std::vector<QPointF> points;
    std::vector<Triangle> triangles;
    bool built = false;
    bool showCircles = true;
    bool delaunayValid = true;
    int draggedIndex = -1;

    void recompute();
    void computeCircumcircle(Triangle &t, const std::vector<QPointF> &pts) const;
    bool isPointInCircumcircle(const Triangle &t, const QPointF &p) const;
    bool verifyDelaunay() const;
    int findPointAt(const QPointF &pos) const;
};

#endif
