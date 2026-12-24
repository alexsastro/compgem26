#ifndef GLOBEWIDGET_H
#define GLOBEWIDGET_H

#include <QWidget>
#include <QTimer>
#include <QPointF>
#include <QColor>
#include <vector>

struct Vec3 {
    double x, y, z;
};

struct Tri3D {
    int i0, i1, i2;
    QColor baseColor;
    bool isEquatorEdge01 = false;
    bool isGridEdge01 = false;
    bool isGridEdge12 = false;
};

struct RenderTri {
    QPointF p0, p1, p2;
    double depth;
    QColor color;
    bool eq01;
    bool gr01;
    bool gr12;
};

class GlobeWidget : public QWidget {
    Q_OBJECT

public:
    explicit GlobeWidget(QWidget *parent = nullptr);
    void setAutoRotate(bool enabled);
    void setShowGrid(bool show);
    void resetView();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private slots:
    void onTimerTick();

private:
    std::vector<Vec3> vertices;
    std::vector<Tri3D> triangles;
    std::vector<QPointF> starNormCoords;
    std::vector<int> starBrightness;

    double yaw = 0.6;
    double pitch = 0.25;
    double zoom = 1.0;

    bool autoRotate = true;
    bool showGrid = true;
    bool dragging = false;
    QPoint lastMousePos;
    QTimer *timer;

    void buildSphere(int stacks, int slices);
    void generateStars(int count);
    QColor samplePlanetColor(double lat, double lon) const;
    Vec3 rotateVec(const Vec3 &v) const;
};

#endif
