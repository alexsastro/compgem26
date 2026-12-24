#include "canvaswidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <algorithm>
#include <cmath>

CanvasWidget::CanvasWidget(QWidget *parent) : QWidget(parent) {
    setMouseTracking(true);
}

void CanvasWidget::emitStageStatus() {
    if (stage == InputStage::DrawingA) {
        emit stageChanged("Этап 1/3: ввод точек A (двойной клик — оболочка A)");
    } else if (stage == InputStage::DrawingB) {
        emit stageChanged("Этап 2/3: ввод точек B (двойной клик — оболочка B и расчет)");
    } else {
        emit stageChanged("Этап 3/3: перетаскивайте точки или меняйте операцию");
    }
}

void CanvasWidget::advanceStage() {
    if (stage == InputStage::DrawingA) {
        if (pointsA.size() >= 3) {
            stage = InputStage::DrawingB;
            recomputeAll();
            emitStageStatus();
            update();
        }
    } else if (stage == InputStage::DrawingB) {
        if (pointsB.size() >= 3) {
            stage = InputStage::Done;
            recomputeAll();
            emitStageStatus();
            update();
        }
    }
}

void CanvasWidget::clearAll() {
    pointsA.clear();
    pointsB.clear();
    hullA.clear();
    hullB.clear();
    resultPath = QPainterPath();
    stage = InputStage::DrawingA;
    draggedPoly = 0;
    draggedIndex = -1;
    emitStageStatus();
    update();
}

void CanvasWidget::setOperation(BoolOp op) {
    currentOp = op;
    recomputeAll();
    update();
}

double CanvasWidget::crossProduct(const QPointF &o, const QPointF &a, const QPointF &b) const {
    return (a.x() - o.x()) * (b.y() - o.y()) - (a.y() - o.y()) * (b.x() - o.x());
}

QPolygonF CanvasWidget::computeConvexHull(const std::vector<QPointF> &inputPts) const {
    QPolygonF res;
    if (inputPts.empty()) return res;

    std::vector<QPointF> pts = inputPts;
    std::sort(pts.begin(), pts.end(), [](const QPointF &a, const QPointF &b) {
        if (std::abs(a.x() - b.x()) > 1e-6) return a.x() < b.x();
        return a.y() < b.y();
    });

    pts.erase(std::unique(pts.begin(), pts.end(), [](const QPointF &a, const QPointF &b) {
        return std::abs(a.x() - b.x()) <= 1e-6 && std::abs(a.y() - b.y()) <= 1e-6;
    }), pts.end());

    if (pts.size() <= 2) {
        for (const auto &p : pts) res << p;
        return res;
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

    for (const auto &p : lower) res << p;
    for (const auto &p : upper) res << p;
    return res;
}

void CanvasWidget::recomputeAll() {
    hullA.clear();
    hullB.clear();
    resultPath = QPainterPath();

    if (stage == InputStage::DrawingB || stage == InputStage::Done) {
        hullA = computeConvexHull(pointsA);
    }
    if (stage == InputStage::Done) {
        hullB = computeConvexHull(pointsB);
    }

    if (hullA.size() >= 3 && hullB.size() >= 3) {
        QPainterPath pathA, pathB;
        pathA.addPolygon(hullA);
        pathA.closeSubpath();
        pathB.addPolygon(hullB);
        pathB.closeSubpath();

        if (currentOp == BoolOp::Intersection) {
            resultPath = pathA.intersected(pathB);
        } else if (currentOp == BoolOp::Union) {
            resultPath = pathA.united(pathB);
        } else if (currentOp == BoolOp::Difference) {
            resultPath = pathA.subtracted(pathB);
        }
    }
}

int CanvasWidget::findPointAt(const std::vector<QPointF> &pts, const QPointF &pos) const {
    const double radius = 8.0;
    for (int i = static_cast<int>(pts.size()) - 1; i >= 0; --i) {
        double dx = pts.at(i).x() - pos.x();
        double dy = pts.at(i).y() - pos.y();
        if (dx * dx + dy * dy <= radius * radius) {
            return i;
        }
    }
    return -1;
}

void CanvasWidget::mousePressEvent(QMouseEvent *event) {
    QPointF pos = event->pos();

    if (event->button() == Qt::LeftButton) {
        int idxB = findPointAt(pointsB, pos);
        if (idxB != -1) {
            draggedPoly = 2;
            draggedIndex = idxB;
            return;
        }
        int idxA = findPointAt(pointsA, pos);
        if (idxA != -1) {
            draggedPoly = 1;
            draggedIndex = idxA;
            return;
        }

        if (stage == InputStage::DrawingA) {
            pointsA.push_back(pos);
            draggedPoly = 1;
            draggedIndex = static_cast<int>(pointsA.size()) - 1;
            update();
        } else if (stage == InputStage::DrawingB) {
            pointsB.push_back(pos);
            draggedPoly = 2;
            draggedIndex = static_cast<int>(pointsB.size()) - 1;
            update();
        }
    } else if (event->button() == Qt::RightButton) {
        int idxB = findPointAt(pointsB, pos);
        if (idxB != -1) {
            pointsB.erase(pointsB.begin() + idxB);
            recomputeAll();
            update();
            return;
        }
        int idxA = findPointAt(pointsA, pos);
        if (idxA != -1) {
            pointsA.erase(pointsA.begin() + idxA);
            recomputeAll();
            update();
        }
    }
}

void CanvasWidget::mouseDoubleClickEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        if (stage == InputStage::DrawingA && pointsA.size() >= 3) {
            if (pointsA.size() > 3) pointsA.pop_back();
            draggedPoly = 0;
            draggedIndex = -1;
            advanceStage();
        } else if (stage == InputStage::DrawingB && pointsB.size() >= 3) {
            if (pointsB.size() > 3) pointsB.pop_back();
            draggedPoly = 0;
            draggedIndex = -1;
            advanceStage();
        }
    }
}

void CanvasWidget::mouseMoveEvent(QMouseEvent *event) {
    if (draggedIndex != -1 && (event->buttons() & Qt::LeftButton)) {
        QPointF pos = event->pos();
        pos.setX(std::clamp(pos.x(), 5.0, static_cast<double>(width() - 5)));
        pos.setY(std::clamp(pos.y(), 5.0, static_cast<double>(height() - 5)));

        if (draggedPoly == 1 && draggedIndex < static_cast<int>(pointsA.size())) {
            pointsA.at(draggedIndex) = pos;
        } else if (draggedPoly == 2 && draggedIndex < static_cast<int>(pointsB.size())) {
            pointsB.at(draggedIndex) = pos;
        }
        recomputeAll();
        update();
    }
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        draggedPoly = 0;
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

    if (stage == InputStage::DrawingA && pointsA.size() >= 2) {
        p.setPen(QPen(QColor(59, 130, 246, 150), 1.5, Qt::DashLine));
        for (size_t i = 0; i + 1 < pointsA.size(); ++i) {
            p.drawLine(pointsA.at(i), pointsA.at(i + 1));
        }
    }
    if (stage == InputStage::DrawingB && pointsB.size() >= 2) {
        p.setPen(QPen(QColor(234, 150, 75, 150), 1.5, Qt::DashLine));
        for (size_t i = 0; i + 1 < pointsB.size(); ++i) {
            p.drawLine(pointsB.at(i), pointsB.at(i + 1));
        }
    }

    if (hullA.size() >= 3) {
        p.setBrush(QColor(59, 130, 246, 35));
        p.setPen(QPen(QColor(59, 130, 246, 200), 1.8));
        p.drawPolygon(hullA);
    }

    if (hullB.size() >= 3) {
        p.setBrush(QColor(245, 158, 11, 35));
        p.setPen(QPen(QColor(234, 138, 45, 200), 1.8));
        p.drawPolygon(hullB);
    }

    if (!resultPath.isEmpty()) {
        p.setBrush(QColor(239, 68, 68, 130));
        p.setPen(QPen(QColor(220, 38, 38, 240), 2.5));
        p.drawPath(resultPath);
    }

    QFont labelFont = p.font();
    labelFont.setPointSize(8);
    labelFont.setBold(true);
    p.setFont(labelFont);

    for (size_t i = 0; i < pointsA.size(); ++i) {
        const auto &pt = pointsA.at(i);
        p.setBrush(Qt::white);
        p.setPen(QPen(QColor(37, 99, 235), 2));
        p.drawEllipse(pt, 4.0, 4.0);
        p.setPen(QColor(30, 64, 175));
        p.drawText(pt + QPointF(6, -4), QString("A%1").arg(i + 1));
    }

    for (size_t i = 0; i < pointsB.size(); ++i) {
        const auto &pt = pointsB.at(i);
        p.setBrush(Qt::white);
        p.setPen(QPen(QColor(217, 119, 6), 2));
        p.drawEllipse(pt, 4.0, 4.0);
        p.setPen(QColor(180, 83, 9));
        p.drawText(pt + QPointF(6, -4), QString("B%1").arg(i + 1));
    }

    QRect legendRect(15, height() - 85, 200, 70);
    p.setBrush(QColor(255, 255, 255, 235));
    p.setPen(QPen(QColor(210, 215, 220), 1));
    p.drawRoundedRect(legendRect, 6, 6);

    p.setBrush(QColor(59, 130, 246, 80));
    p.setPen(QPen(QColor(59, 130, 246), 1.5));
    p.drawRoundedRect(25, height() - 75, 13, 13, 3, 3);
    p.setPen(Qt::black);
    p.drawText(45, height() - 64, "многоугольник A");

    p.setBrush(QColor(245, 158, 11, 80));
    p.setPen(QPen(QColor(234, 138, 45), 1.5));
    p.drawRoundedRect(25, height() - 55, 13, 13, 3, 3);
    p.setPen(Qt::black);
    p.drawText(45, height() - 44, "многоугольник B");

    p.setBrush(QColor(239, 68, 68, 150));
    p.setPen(QPen(QColor(220, 38, 38), 1.5));
    p.drawRoundedRect(25, height() - 35, 13, 13, 3, 3);
    p.setPen(Qt::black);




	QString opStr = (currentOp == BoolOp::Intersection) ? "результат: A ∩ B"
: (currentOp == BoolOp::Union)        ? "результат: A ∪ B"
: "результат: A \ B";
p.drawText(45, height() - 24, opStr);
}
