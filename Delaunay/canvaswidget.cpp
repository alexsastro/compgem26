#include "canvaswidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <algorithm>
#include <cmath>

CanvasWidget::CanvasWidget(QWidget *parent) : QWidget(parent) {
    setMouseTracking(true);
}

void CanvasWidget::buildTriangulation() {
    built = true;
    recompute();
    update();
}

void CanvasWidget::clearAll() {
    points.clear();
    triangles.clear();
    built = false;
    delaunayValid = true;
    draggedIndex = -1;
    update();
}

void CanvasWidget::setShowCircles(bool show) {
    showCircles = show;
    update();
}

void CanvasWidget::computeCircumcircle(Triangle &t, const std::vector<QPointF> &pts) const {
    const QPointF &p1 = pts.at(t.a);
    const QPointF &p2 = pts.at(t.b);
    const QPointF &p3 = pts.at(t.c);

    double d = 2.0 * (p1.x() * (p2.y() - p3.y()) +
                      p2.x() * (p3.y() - p1.y()) +
                      p3.x() * (p1.y() - p2.y()));

    if (std::abs(d) < 1e-9) {
        t.validCircle = false;
        t.radiusSq = 0.0;
        t.radius = 0.0;
        return;
    }

    double p1Sq = p1.x() * p1.x() + p1.y() * p1.y();
    double p2Sq = p2.x() * p2.x() + p2.y() * p2.y();
    double p3Sq = p3.x() * p3.x() + p3.y() * p3.y();

    double ux = (p1Sq * (p2.y() - p3.y()) + p2Sq * (p3.y() - p1.y()) + p3Sq * (p1.y() - p2.y())) / d;
    double uy = (p1Sq * (p3.x() - p2.x()) + p2Sq * (p1.x() - p3.x()) + p3Sq * (p2.x() - p1.x())) / d;

    t.center = QPointF(ux, uy);
    double dx = p1.x() - ux;
    double dy = p1.y() - uy;
    t.radiusSq = dx * dx + dy * dy;
    t.radius = std::sqrt(t.radiusSq);
    t.validCircle = true;
}

bool CanvasWidget::isPointInCircumcircle(const Triangle &t, const QPointF &p) const {
    if (!t.validCircle) return false;
    double dx = p.x() - t.center.x();
    double dy = p.y() - t.center.y();
    return (dx * dx + dy * dy) < (t.radiusSq - 1e-6);
}

bool CanvasWidget::verifyDelaunay() const {
    for (const auto &t : triangles) {
        if (!t.validCircle) continue;
        for (int i = 0; i < static_cast<int>(points.size()); ++i) {
            if (i == t.a || i == t.b || i == t.c) continue;
            if (isPointInCircumcircle(t, points.at(i))) {
                return false;
            }
        }
    }
    return true;
}

void CanvasWidget::recompute() {
    triangles.clear();
    if (points.size() < 3) {
        delaunayValid = true;
        return;
    }

    std::vector<QPointF> pts = points;
    int n = static_cast<int>(pts.size());

    double minX = pts.at(0).x(), minY = pts.at(0).y();
    double maxX = minX, maxY = minY;
    for (const auto &p : pts) {
        minX = std::min(minX, p.x());
        minY = std::min(minY, p.y());
        maxX = std::max(maxX, p.x());
        maxY = std::max(maxY, p.y());
    }

    double dx = maxX - minX;
    double dy = maxY - minY;
    double deltaMax = std::max(dx, dy);
    if (deltaMax < 1.0) deltaMax = 100.0;
    double midx = (minX + maxX) * 0.5;
    double midy = (minY + maxY) * 0.5;

    pts.emplace_back(midx - 20.0 * deltaMax, midy - deltaMax);
    pts.emplace_back(midx, midy + 20.0 * deltaMax);
    pts.emplace_back(midx + 20.0 * deltaMax, midy - deltaMax);

    Triangle superTri{n, n + 1, n + 2, QPointF(), 0.0, 0.0, false, QColor()};
    computeCircumcircle(superTri, pts);
    triangles.push_back(superTri);

    for (int i = 0; i < n; ++i) {
        std::vector<Triangle> badTriangles;
        std::vector<Triangle> goodTriangles;

        for (const auto &t : triangles) {
            if (isPointInCircumcircle(t, pts.at(i))) {
                badTriangles.push_back(t);
            } else {
                goodTriangles.push_back(t);
            }
        }

        std::vector<Edge> polygon;
        for (size_t j = 0; j < badTriangles.size(); ++j) {
            std::vector<Edge> edges = {
                {badTriangles.at(j).a, badTriangles.at(j).b},
                {badTriangles.at(j).b, badTriangles.at(j).c},
                {badTriangles.at(j).c, badTriangles.at(j).a}
            };
            for (const auto &e : edges) {
                bool shared = false;
                for (size_t k = 0; k < badTriangles.size(); ++k) {
                    if (j == k) continue;
                    std::vector<Edge> otherEdges = {
                        {badTriangles.at(k).a, badTriangles.at(k).b},
                        {badTriangles.at(k).b, badTriangles.at(k).c},
                        {badTriangles.at(k).c, badTriangles.at(k).a}
                    };
                    if (e == otherEdges.at(0) || e == otherEdges.at(1) || e == otherEdges.at(2)) {
                        shared = true;
                        break;
                    }
                }
                if (!shared) {
                    polygon.push_back(e);
                }
            }
        }

        triangles = goodTriangles;
        for (const auto &e : polygon) {
            Triangle newTri{e.u, e.v, i, QPointF(), 0.0, 0.0, false, QColor()};
            computeCircumcircle(newTri, pts);
            if (newTri.validCircle) {
                triangles.push_back(newTri);
            }
        }
    }

    triangles.erase(std::remove_if(triangles.begin(), triangles.end(), [n](const Triangle &t) {
        return t.a >= n || t.b >= n || t.c >= n;
    }), triangles.end());

    for (size_t i = 0; i < triangles.size(); ++i) {
        int hue = static_cast<int>((155 + (i * 29) % 45));
        int sat = static_cast<int>(130 + (i * 17) % 60);
        int val = static_cast<int>(185 + (i * 13) % 45);
        QColor col = QColor::fromHsv(hue, sat, val, 65);
        triangles.at(i).color = col;
    }

    delaunayValid = verifyDelaunay();
}

int CanvasWidget::findPointAt(const QPointF &pos) const {
    const double radius = 8.0;
    for (int i = static_cast<int>(points.size()) - 1; i >= 0; --i) {
        double dx = points.at(i).x() - pos.x();
        double dy = points.at(i).y() - pos.y();
        if (dx * dx + dy * dy <= radius * radius) {
            return i;
        }
    }
    return -1;
}

void CanvasWidget::mousePressEvent(QMouseEvent *event) {
    QPointF pos = event->pos();
    int idx = findPointAt(pos);

    if (event->button() == Qt::LeftButton) {
        if (idx != -1) {
            draggedIndex = idx;
        } else {
            bool duplicate = false;
            for (const auto &pt : points) {
                if (std::hypot(pt.x() - pos.x(), pt.y() - pos.y()) < 2.0) {
                    duplicate = true;
                    break;
                }
            }
            if (!duplicate) {
                points.push_back(pos);
                draggedIndex = static_cast<int>(points.size()) - 1;
                if (built) recompute();
                update();
            }
        }
    } else if (event->button() == Qt::RightButton) {
        if (idx != -1) {
            points.erase(points.begin() + idx);
            if (built) recompute();
            update();
        }
    }
}

void CanvasWidget::mouseMoveEvent(QMouseEvent *event) {
    if (draggedIndex != -1 && (event->buttons() & Qt::LeftButton)) {
        QPointF pos = event->pos();
        pos.setX(std::clamp(pos.x(), 5.0, static_cast<double>(width() - 5)));
        pos.setY(std::clamp(pos.y(), 5.0, static_cast<double>(height() - 5)));
        points.at(draggedIndex) = pos;
        if (built) recompute();
        update();
    }
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        draggedIndex = -1;
    }
}

void CanvasWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    p.fillRect(rect(), Qt::white);

    p.setPen(QPen(QColor(238, 240, 244), 1));
    int step = 25;
    for (int x = 0; x < width(); x += step) p.drawLine(x, 0, x, height());
    for (int y = 0; y < height(); y += step) p.drawLine(0, y, width(), y);

    if (built && !triangles.empty()) {
        if (showCircles) {
            p.setBrush(Qt::NoBrush);
            p.setPen(QPen(QColor(170, 178, 188, 130), 1.0));
            for (const auto &t : triangles) {
                if (t.validCircle && t.radius < 3000.0) {
                    p.drawEllipse(t.center, t.radius, t.radius);
                }
            }
        }

        for (const auto &t : triangles) {
            QPolygonF poly;
            poly << points.at(t.a) << points.at(t.b) << points.at(t.c);
            p.setBrush(t.color);
            p.setPen(QPen(QColor(55, 165, 145, 220), 1.8));
            p.drawPolygon(poly);
        }
    }

    for (const auto &pt : points) {
        p.setBrush(Qt::white);
        p.setPen(QPen(QColor(46, 125, 160), 2));
        p.drawEllipse(pt, 4.5, 4.5);
    }

    QRect legendRect(15, height() - 82, 235, 67);
    p.setBrush(QColor(255, 255, 255, 235));
    p.setPen(QPen(QColor(210, 215, 220), 1));
    p.drawRoundedRect(legendRect, 6, 6);

    p.setBrush(QColor(55, 165, 145, 90));
    p.setPen(QPen(QColor(55, 165, 145), 1.5));
    p.drawRoundedRect(25, height() - 72, 14, 14, 3, 3);
    p.setPen(Qt::black);
    p.drawText(46, height() - 61, "треугольники Делоне");

    p.setBrush(QColor(150, 160, 175, 120));
    p.setPen(QPen(QColor(130, 140, 155), 1.5));
    p.drawRoundedRect(25, height() - 52, 14, 14, 3, 3);
    p.setPen(Qt::black);
    p.drawText(46, height() - 41, "описанные окружности");

    p.setPen(delaunayValid ? QColor(34, 139, 34) : Qt::red);
    QString checkText = built
        ? (delaunayValid ? "✓ Условие Делоне выполнено" : "✗ Нарушено условие Делоне")
        : "Ожидание построения...";
    p.drawText(25, height() - 22, checkText);
}
