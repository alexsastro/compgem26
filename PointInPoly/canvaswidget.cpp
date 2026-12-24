#include "canvaswidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <algorithm>
#include <cmath>

CanvasWidget::CanvasWidget(QWidget *parent) : QWidget(parent) {
    setMouseTracking(true);
}

void CanvasWidget::emitHint() {
    if (stage == AppStage::DrawingVertices) {
        emit hintChanged("Этап 1: кликами задайте вершины (двойной клик — оболочка)");
    } else if (stage == AppStage::WaitingForP) {
        emit hintChanged("Этап 2: кликните в любое место, чтобы поставить точку P");
    } else {
        emit hintChanged("Этап 3: перетаскивайте точку P или вершины многоугольника");
    }
}

void CanvasWidget::finishPolygon() {
    if (stage == AppStage::DrawingVertices && rawPoints.size() >= 3) {
        recomputeHull();
        if (hull.size() >= 3) {
            stage = AppStage::WaitingForP;
            emitHint();
            update();
        }
    }
}

void CanvasWidget::clearAll() {
    rawPoints.clear();
    hull.clear();
    hasP = false;
    pState = PointState::None;
    stage = AppStage::DrawingVertices;
    draggedVertex = -1;
    draggingP = false;
    emitHint();
    update();
}

void CanvasWidget::setTolerance(double eps) {
    tolerance = eps;
    evaluatePointP();
    update();
}

double CanvasWidget::crossProduct(const QPointF &o, const QPointF &a, const QPointF &b) const {
    return (a.x() - o.x()) * (b.y() - o.y()) - (a.y() - o.y()) * (b.x() - o.x());
}

double CanvasWidget::distToSegment(const QPointF &p, const QPointF &a, const QPointF &b) const {
    double dx = b.x() - a.x();
    double dy = b.y() - a.y();
    double lenSq = dx * dx + dy * dy;
    if (lenSq < 1e-9) {
        return std::hypot(p.x() - a.x(), p.y() - a.y());
    }
    double t = ((p.x() - a.x()) * dx + (p.y() - a.y()) * dy) / lenSq;
    t = std::clamp(t, 0.0, 1.0);
    double projX = a.x() + t * dx;
    double projY = a.y() + t * dy;
    return std::hypot(p.x() - projX, p.y() - projY);
}

void CanvasWidget::recomputeHull() {
    hull.clear();
    if (rawPoints.empty()) return;

    std::vector<QPointF> pts = rawPoints;
    std::sort(pts.begin(), pts.end(), [](const QPointF &a, const QPointF &b) {
        if (std::abs(a.x() - b.x()) > 1e-6) return a.x() < b.x();
        return a.y() < b.y();
    });

    pts.erase(std::unique(pts.begin(), pts.end(), [](const QPointF &a, const QPointF &b) {
        return std::abs(a.x() - b.x()) <= 1e-6 && std::abs(a.y() - b.y()) <= 1e-6;
    }), pts.end());

    if (pts.size() <= 2) {
        hull = pts;
        return;
    }

    std::vector<QPointF> lower, upper;
    for (const auto &p : pts) {
        while (lower.size() >= 2 && crossProduct(lower.at(lower.size() - 2), lower.back(), p) <= 1e-6) {
            lower.pop_back();
        }
        lower.push_back(p);
    }

    for (int i = static_cast<int>(pts.size()) - 1; i >= 0; --i) {
        const auto &p = pts.at(i);
        while (upper.size() >= 2 && crossProduct(upper.at(upper.size() - 2), upper.back(), p) <= 1e-6) {
            upper.pop_back();
        }
        upper.push_back(p);
    }

    lower.pop_back();
    upper.pop_back();

    hull = lower;
    hull.insert(hull.end(), upper.begin(), upper.end());
}

void CanvasWidget::evaluatePointP() {
    if (!hasP || hull.size() < 3) {
        pState = PointState::None;
        return;
    }

    int n = static_cast<int>(hull.size());
    for (int i = 0; i < n; ++i) {
        const QPointF &a = hull.at(i);
        const QPointF &b = hull.at((i + 1) % n);
        if (distToSegment(pointP, a, b) <= tolerance) {
            pState = PointState::OnBoundary;
            return;
        }
    }

    bool allPositive = true;
    bool allNegative = true;
    for (int i = 0; i < n; ++i) {
        const QPointF &a = hull.at(i);
        const QPointF &b = hull.at((i + 1) % n);
        double cp = crossProduct(a, b, pointP);
        if (cp < 0) allPositive = false;
        if (cp > 0) allNegative = false;
    }

    if (allPositive || allNegative) {
        pState = PointState::Inside;
    } else {
        pState = PointState::Outside;
    }
}

int CanvasWidget::findVertexAt(const QPointF &pos) const {
    const double r = 8.0;
    for (int i = static_cast<int>(rawPoints.size()) - 1; i >= 0; --i) {
        if (std::hypot(rawPoints.at(i).x() - pos.x(), rawPoints.at(i).y() - pos.y()) <= r) {
            return i;
        }
    }
    return -1;
}

void CanvasWidget::mousePressEvent(QMouseEvent *event) {
    QPointF pos = event->pos();

    if (event->button() == Qt::LeftButton) {
        if (hasP && std::hypot(pointP.x() - pos.x(), pointP.y() - pos.y()) <= 10.0) {
            draggingP = true;
            return;
        }

        int idx = findVertexAt(pos);
        if (idx != -1) {
            draggedVertex = idx;
            return;
        }

        if (stage == AppStage::DrawingVertices) {
            rawPoints.push_back(pos);
            draggedVertex = static_cast<int>(rawPoints.size()) - 1;
            update();
        } else if (stage == AppStage::WaitingForP) {
            pointP = pos;
            hasP = true;
            draggingP = true;
            stage = AppStage::InteractiveP;
            evaluatePointP();
            emitHint();
            update();
        } else if (stage == AppStage::InteractiveP) {
            pointP = pos;
            draggingP = true;
            evaluatePointP();
            update();
        }
    } else if (event->button() == Qt::RightButton) {
        int idx = findVertexAt(pos);
        if (idx != -1 && rawPoints.size() > 3) {
            rawPoints.erase(rawPoints.begin() + idx);
            if (stage != AppStage::DrawingVertices) {
                recomputeHull();
                evaluatePointP();
            }
            update();
        }
    }
}

void CanvasWidget::mouseDoubleClickEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && stage == AppStage::DrawingVertices) {
        if (rawPoints.size() > 3) {
            rawPoints.pop_back();
        }
        draggedVertex = -1;
        finishPolygon();
    }
}

void CanvasWidget::mouseMoveEvent(QMouseEvent *event) {
    QPointF pos = event->pos();
    pos.setX(std::clamp(pos.x(), 5.0, static_cast<double>(width() - 5)));
    pos.setY(std::clamp(pos.y(), 5.0, static_cast<double>(height() - 5)));

    if (draggingP && (event->buttons() & Qt::LeftButton)) {
        pointP = pos;
        evaluatePointP();
        update();
    } else if (draggedVertex != -1 && (event->buttons() & Qt::LeftButton)) {
        rawPoints.at(draggedVertex) = pos;
        if (stage != AppStage::DrawingVertices) {
            recomputeHull();
            evaluatePointP();
        }
        update();
    }
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        draggedVertex = -1;
        draggingP = false;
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

    if (stage == AppStage::DrawingVertices && rawPoints.size() >= 2) {
        p.setPen(QPen(QColor(71, 85, 105, 160), 1.5, Qt::DashLine));
        for (size_t i = 0; i + 1 < rawPoints.size(); ++i) {
            p.drawLine(rawPoints.at(i), rawPoints.at(i + 1));
        }
    }

    if (stage != AppStage::DrawingVertices && hull.size() >= 3) {
        QPolygonF poly;
        for (const auto &pt : hull) poly << pt;
        p.setBrush(QColor(148, 163, 184, 65));
        p.setPen(QPen(QColor(71, 85, 105, 220), 2.0));
        p.drawPolygon(poly);
    }

    QFont numFont = p.font();
    numFont.setPointSize(8);
    p.setFont(numFont);

    for (size_t i = 0; i < rawPoints.size(); ++i) {
        const auto &pt = rawPoints.at(i);
        p.setBrush(Qt::white);
        p.setPen(QPen(QColor(59, 130, 246), 1.8));
        p.drawEllipse(pt, 3.8, 3.8);
        p.setPen(QColor(30, 41, 59));
        p.drawText(pt + QPointF(6, -4), QString::number(i + 1));
    }

    if (hasP) {
        QColor pColor;
        QString statusText;
        if (pState == PointState::Inside) {
            pColor = QColor(22, 163, 74);
            statusText = "P: внутри";
        } else if (pState == PointState::Outside) {
            pColor = QColor(220, 38, 38);
            statusText = "P: снаружи";
        } else {
            pColor = QColor(234, 179, 8);
            statusText = "P: на границе";
        }

        p.setBrush(pColor);
        p.setPen(QPen(pColor.darker(125), 2.0));
        p.drawEllipse(pointP, 6.0, 6.0);

        QFont pFont = p.font();
        pFont.setPointSize(9);
        pFont.setBold(true);
        p.setFont(pFont);
        p.setPen(pColor.darker(130));
        p.drawText(pointP + QPointF(10, 4), statusText);
    }

    QRect legendRect(15, height() - 82, 130, 67);
    p.setBrush(QColor(255, 255, 255, 235));
    p.setPen(QPen(QColor(210, 215, 220), 1));
    p.drawRoundedRect(legendRect, 6, 6);

    QFont legFont = p.font();
    legFont.setPointSize(8);
    legFont.setBold(false);
    p.setFont(legFont);

    p.setBrush(QColor(22, 163, 74));
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(25, height() - 72, 12, 12, 3, 3);
    p.setPen(Qt::black);
    p.drawText(43, height() - 62, "внутри");

    p.setBrush(QColor(220, 38, 38));
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(25, height() - 53, 12, 12, 3, 3);
    p.setPen(Qt::black);
    p.drawText(43, height() - 43, "снаружи");

    p.setBrush(QColor(234, 179, 8));
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(25, height() - 34, 12, 12, 3, 3);
    p.setPen(Qt::black);
    p.drawText(43, height() - 24, "на границе");
}
