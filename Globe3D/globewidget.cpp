#include "globewidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include <algorithm>
#include <cmath>
#include <random>

GlobeWidget::GlobeWidget(QWidget *parent) : QWidget(parent) {
    buildSphere(72, 142);
    generateStars(180);

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &GlobeWidget::onTimerTick);
    timer->start(16);
}

void GlobeWidget::setAutoRotate(bool enabled) {
    autoRotate = enabled;
}

void GlobeWidget::setShowGrid(bool show) {
    showGrid = show;
    update();
}

void GlobeWidget::resetView() {
    yaw = 0.6;
    pitch = 0.25;
    zoom = 1.0;
    update();
}

void GlobeWidget::onTimerTick() {
    if (autoRotate && !dragging) {
        yaw += 0.008;
        update();
    }
}

void GlobeWidget::generateStars(int count) {
    std::mt19937 rng(42);
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    std::uniform_int_distribution<int> bright(90, 240);
    starNormCoords.reserve(count);
    starBrightness.reserve(count);
    for (int i = 0; i < count; ++i) {
        starNormCoords.emplace_back(dist(rng), dist(rng));
        starBrightness.push_back(bright(rng));
    }
}

QColor GlobeWidget::samplePlanetColor(double lat, double lon) const {
    double absLat = std::abs(lat);
    double n = std::sin(lon * 2.0 + 0.4) * std::cos(lat * 2.2)
             + 0.55 * std::sin(lon * 4.0 - 0.8) * std::sin(lat * 3.5 + 0.5)
             + 0.30 * std::cos(lon * 7.0 + lat * 6.0)
             + 0.15 * std::sin(lon * 13.0 - lat * 11.0);

    if (absLat > 1.32 + 0.06 * std::sin(lon * 5.0)) {
        return QColor(238, 244, 250);
    }

    if (n > 0.12) {
        if (n > 0.75) return QColor(145, 130, 95);
        if (absLat > 0.95) return QColor(65, 115, 75);
        if (absLat < 0.38 && n > 0.38) return QColor(185, 165, 95);
        return QColor(48, 138, 72);
    } else if (n > 0.02) {
        return QColor(34, 135, 175);
    } else {
        return QColor(22, 85, 155);
    }
}

void GlobeWidget::buildSphere(int stacks, int slices) {
    vertices.clear();
    triangles.clear();

    const double pi = std::acos(-1.0);
    for (int i = 0; i <= stacks; ++i) {
        double v = static_cast<double>(i) / stacks;
        double lat = (0.5 - v) * pi;
        double y = std::sin(lat);
        double r = std::cos(lat);

        for (int j = 0; j <= slices; ++j) {
            double u = static_cast<double>(j) / slices;
            double lon = u * 2.0 * pi;
            double x = r * std::cos(lon);
            double z = r * std::sin(lon);
            vertices.push_back({x, y, z});
        }
    }

    int stride = slices + 1;
    int equatorStack = stacks / 2;

    for (int i = 0; i < stacks; ++i) {
        bool latGrid = (i % 6 == 0);
        bool isEq = (i == equatorStack);

        for (int j = 0; j < slices; ++j) {
            int a = i * stride + j;
            int b = a + 1;
            int c = (i + 1) * stride + j;
            int d = c + 1;

            double latMid = (0.5 - (i + 0.5) / stacks) * pi;
            double lonMid = ((j + 0.5) / slices) * 2.0 * pi;
            QColor col = samplePlanetColor(latMid, lonMid);

            bool lonGrid = (j % 12 == 0);

            Tri3D t1{a, b, c, col, isEq, latGrid, lonGrid};
            Tri3D t2{b, d, c, col, false, false, false};

            triangles.push_back(t1);
            triangles.push_back(t2);
        }
    }
}

Vec3 GlobeWidget::rotateVec(const Vec3 &v) const {
    double cy = std::cos(yaw);
    double sy = std::sin(yaw);
    double x1 = v.x * cy + v.z * sy;
    double z1 = -v.x * sy + v.z * cy;
    double y1 = v.y;

    double cp = std::cos(pitch);
    double sp = std::sin(pitch);
    double y2 = y1 * cp - z1 * sp;
    double z2 = y1 * sp + z1 * cp;

    return {x1, y2, z2};
}

void GlobeWidget::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        dragging = true;
        lastMousePos = event->pos();
    }
}

void GlobeWidget::mouseMoveEvent(QMouseEvent *event) {
    if (dragging && (event->buttons() & Qt::LeftButton)) {
        QPoint delta = event->pos() - lastMousePos;
        lastMousePos = event->pos();
        yaw += delta.x() * 0.008;
        pitch += delta.y() * 0.008;
        pitch = std::clamp(pitch, -1.45, 1.45);
        update();
    }
}

void GlobeWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        dragging = false;
    }
}

void GlobeWidget::wheelEvent(QWheelEvent *event) {
    double steps = event->angleDelta().y() / 120.0;
    zoom *= std::pow(1.12, steps);
    zoom = std::clamp(zoom, 0.4, 3.2);
    update();
}

void GlobeWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    p.fillRect(rect(), QColor(12, 16, 26));

    for (size_t i = 0; i < starNormCoords.size(); ++i) {
        int sx = static_cast<int>(starNormCoords.at(i).x() * width());
        int sy = static_cast<int>(starNormCoords.at(i).y() * height());
        int b = starBrightness.at(i);
        p.setPen(QColor(b, b, std::min(255, b + 20)));
        p.drawPoint(sx, sy);
    }

    double cx = width() * 0.5;
    double cy = height() * 0.5;
    double baseRadius = std::min(width(), height()) * 0.34 * zoom;
    double camDist = 3.2;

    auto project = [&](const Vec3 &rv) -> QPointF {
        double scale = camDist / (camDist - rv.z);
        return QPointF(cx + rv.x * baseRadius * scale,
                       cy - rv.y * baseRadius * scale);
    };

    Vec3 northPole = rotateVec({0.0, 1.32, 0.0});
    Vec3 southPole = rotateVec({0.0, -1.32, 0.0});
    Vec3 northSurface = rotateVec({0.0, 1.0, 0.0});
    Vec3 southSurface = rotateVec({0.0, -1.0, 0.0});

    if (southPole.z < 0.0) {
        p.setPen(QPen(QColor(220, 75, 75, 180), 2.0));
        p.drawLine(project(southSurface), project(southPole));
    }
    if (northPole.z < 0.0) {
        p.setPen(QPen(QColor(220, 75, 75, 180), 2.0));
        p.drawLine(project(northSurface), project(northPole));
    }

    std::vector<Vec3> rotVerts(vertices.size());
    std::vector<QPointF> projVerts(vertices.size());
    for (size_t i = 0; i < vertices.size(); ++i) {
        rotVerts.at(i) = rotateVec(vertices.at(i));
        projVerts.at(i) = project(rotVerts.at(i));
    }

    Vec3 lightDir{-0.45, 0.55, 0.70};
    double lLen = std::hypot(lightDir.x, std::hypot(lightDir.y, lightDir.z));
    lightDir.x /= lLen;
    lightDir.y /= lLen;
    lightDir.z /= lLen;

    std::vector<RenderTri> visible;
    visible.reserve(triangles.size() / 2);

    for (const auto &t : triangles) {
        const Vec3 &v0 = rotVerts.at(t.i0);
        const Vec3 &v1 = rotVerts.at(t.i1);
        const Vec3 &v2 = rotVerts.at(t.i2);

        double nx = (v0.x + v1.x + v2.x) / 3.0;
        double ny = (v0.y + v1.y + v2.y) / 3.0;
        double nz = (v0.z + v1.z + v2.z) / 3.0;

        double toCamX = 0.0 - nx;
        double toCamY = 0.0 - ny;
        double toCamZ = camDist - nz;
        if (nx * toCamX + ny * toCamY + nz * toCamZ <= 0.0) {
            continue;
        }

        double diff = std::max(0.0, nx * lightDir.x + ny * lightDir.y + nz * lightDir.z);
        double shade = 0.28 + 0.72 * diff;

        int r = std::clamp(static_cast<int>(t.baseColor.red() * shade), 0, 255);
        int g = std::clamp(static_cast<int>(t.baseColor.green() * shade), 0, 255);
        int b = std::clamp(static_cast<int>(t.baseColor.blue() * shade), 0, 255);

        visible.push_back({
            projVerts.at(t.i0),
            projVerts.at(t.i1),
            projVerts.at(t.i2),
            nz,
            QColor(r, g, b),
            t.isEquatorEdge01,
            t.isGridEdge01,
            t.isGridEdge12
        });
    }

    std::sort(visible.begin(), visible.end(), [](const RenderTri &a, const RenderTri &b) {
        return a.depth < b.depth;
    });

    for (const auto &rt : visible) {
        QPolygonF poly;
        poly << rt.p0 << rt.p1 << rt.p2;
        p.setBrush(rt.color);
        p.setPen(QPen(rt.color, 0.6));
        p.drawPolygon(poly);

        if (showGrid) {
            if (rt.eq01) {
                p.setPen(QPen(QColor(235, 200, 60, 220), 1.6));
                p.drawLine(rt.p0, rt.p1);
            } else if (rt.gr01) {
                p.setPen(QPen(QColor(255, 255, 255, 45), 0.8));
                p.drawLine(rt.p0, rt.p1);
            }
            if (rt.gr12) {
                p.setPen(QPen(QColor(255, 255, 255, 45), 0.8));
                p.drawLine(rt.p1, rt.p2);
            }
        }
    }

    if (southPole.z >= 0.0) {
        p.setPen(QPen(QColor(220, 75, 75, 220), 2.2));
        p.drawLine(project(southSurface), project(southPole));
    }
    if (northPole.z >= 0.0) {
        p.setPen(QPen(QColor(220, 75, 75, 220), 2.2));
        p.drawLine(project(northSurface), project(northPole));
    }

    p.setPen(QColor(180, 190, 205));
    QFont infoFont = p.font();
    infoFont.setPointSize(9);
    p.setFont(infoFont);
    p.drawText(14, 24, "ЛКМ — вращать • колесо — масштаб");
    p.drawText(14, height() - 14,
               QString("Треугольников: %1, видно: %2")
                   .arg(triangles.size())
                   .arg(visible.size()));
}
