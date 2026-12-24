#include "canvaswidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <algorithm>
#include <cmath>

CanvasWidget::CanvasWidget(QWidget *parent) : QWidget(parent) {
    setMouseTracking(true);
}

void CanvasWidget::setShowQuad(bool show) {
    showQuad = show;
    update();
}

void CanvasWidget::setShowCubic(bool show) {
    showCubic = show;
    update();
}

void CanvasWidget::setShowGeneral(bool show) {
    showGeneral = show;
    update();
}

void CanvasWidget::setShowDeCasteljau(bool show) {
    showDeCasteljau = show;
    update();
}

void CanvasWidget::setParameterT(double t) {
    paramT = t;
    update();
}

void CanvasWidget::clearAll() {
    points.clear();
    draggedIndex = -1;
    update();
}

QPointF CanvasWidget::evalDeCasteljau(const std::vector<QPointF> &ctrl, double t) const {
    if (ctrl.empty()) return QPointF();
    std::vector<QPointF> tmp = ctrl;
    int n = static_cast<int>(tmp.size());
    for (int r = 1; r < n; ++r) {
        for (int i = 0; i < n - r; ++i) {
            tmp.at(i) = (1.0 - t) * tmp.at(i) + t * tmp.at(i + 1);
        }
    }
    return tmp.at(0);
}

std::vector<std::vector<QPointF>> CanvasWidget::getDeCasteljauLevels(const std::vector<QPointF> &ctrl, double t) const {
    std::vector<std::vector<QPointF>> levels;
    if (ctrl.empty()) return levels;
    levels.push_back(ctrl);
    while (levels.back().size() > 1) {
        const auto &prev = levels.back();
        std::vector<QPointF> next;
        next.reserve(prev.size() - 1);
        for (size_t i = 0; i + 1 < prev.size(); ++i) {
            next.push_back((1.0 - t) * prev.at(i) + t * prev.at(i + 1));
        }
        levels.push_back(next);
    }
    return levels;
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
            points.push_back(pos);
            draggedIndex = static_cast<int>(points.size()) - 1;
            update();
        }
    } else if (event->button() == Qt::RightButton) {
        if (idx != -1) {
            points.erase(points.begin() + idx);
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

    int n = static_cast<int>(points.size());

    if (n >= 2) {
        p.setPen(QPen(QColor(156, 163, 175, 160), 1.3));
        for (int i = 0; i + 1 < n; ++i) {
            p.drawLine(points.at(i), points.at(i + 1));
        }
    }

    const int samples = 120;

    if (showQuad && n >= 3) {
        p.setPen(QPen(QColor(37, 99, 235, 220), 2.2));
        p.setBrush(Qt::NoBrush);
        for (int start = 0; start + 2 < n; start += 2) {
            std::vector<QPointF> seg = {points.at(start), points.at(start + 1), points.at(start + 2)};
            QPainterPath path;
            path.moveTo(seg.at(0));
            for (int s = 1; s <= samples; ++s) {
                double t = static_cast<double>(s) / samples;
                path.lineTo(evalDeCasteljau(seg, t));
            }
            p.drawPath(path);
        }
    }

    if (showCubic && n >= 4) {
        p.setPen(QPen(QColor(22, 163, 74, 220), 2.2));
        p.setBrush(Qt::NoBrush);
        for (int start = 0; start + 3 < n; start += 3) {
            std::vector<QPointF> seg = {
                points.at(start), points.at(start + 1),
                points.at(start + 2), points.at(start + 3)
            };
            QPainterPath path;
            path.moveTo(seg.at(0));
            for (int s = 1; s <= samples; ++s) {
                double t = static_cast<double>(s) / samples;
                path.lineTo(evalDeCasteljau(seg, t));
            }
            p.drawPath(path);
        }
    }

    if (showGeneral && n >= 2) {
        p.setPen(QPen(QColor(147, 51, 234, 230), 2.6));
        p.setBrush(Qt::NoBrush);
        QPainterPath path;
        path.moveTo(points.at(0));
        for (int s = 1; s <= samples * 2; ++s) {
            double t = static_cast<double>(s) / (samples * 2);
            path.lineTo(evalDeCasteljau(points, t));
        }
        p.drawPath(path);
    }

    if (showDeCasteljau && n >= 2) {
        auto levels = getDeCasteljauLevels(points, paramT);
        for (size_t lvl = 1; lvl + 1 < levels.size(); ++lvl) {
            int hue = static_cast<int>((45 + lvl * 35) % 360);
            QColor lvlColor = QColor::fromHsv(hue, 180, 190, 140);
            p.setPen(QPen(lvlColor, 1.3));
            const auto &pts = levels.at(lvl);
            for (size_t i = 0; i + 1 < pts.size(); ++i) {
                p.drawLine(pts.at(i), pts.at(i + 1));
            }
            p.setBrush(lvlColor);
            for (const auto &pt : pts) {
                p.drawEllipse(pt, 2.8, 2.8);
            }
        }
        if (!levels.empty() && !levels.back().empty()) {
            QPointF finalPt = levels.back().at(0);
            p.setBrush(QColor(220, 38, 38));
            p.setPen(QPen(Qt::white, 1.5));
            p.drawEllipse(finalPt, 5.5, 5.5);
        }
    }

    QFont labelFont = p.font();
    labelFont.setPointSize(8);
    labelFont.setBold(true);
    p.setFont(labelFont);

    for (int i = 0; i < n; ++i) {
        const auto &pt = points.at(i);
        p.setBrush(Qt::white);
        p.setPen(QPen(QColor(37, 99, 235), 2.0));
        p.drawEllipse(pt, 4.0, 4.0);
        p.setPen(QColor(30, 58, 138));
        p.drawText(pt + QPointF(6, -5), QString("P%1").arg(i));
    }

    QRect legendRect(15, height() - 122, 265, 107);
    p.setBrush(QColor(255, 255, 255, 235));
    p.setPen(QPen(QColor(210, 215, 220), 1));
    p.drawRoundedRect(legendRect, 6, 6);

    QFont legFont = p.font();
    legFont.setPointSize(8);
    legFont.setBold(false);
    p.setFont(legFont);

    int yBase = height() - 110;
    auto drawLegendRow = [&](int row, QColor col, const QString &text) {
        int y = yBase + row * 19;
        p.setBrush(col);
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(25, y, 12, 12, 3, 3);
        p.setPen(Qt::black);
        p.drawText(44, y + 10, text);
    };

    drawLegendRow(0, QColor(37, 99, 235), "квадратичная, составная");
    drawLegendRow(1, QColor(22, 163, 74), "кубическая, составная");
    int deg = std::max(0, n - 1);
    drawLegendRow(2, QColor(147, 51, 234), QString("одна кривая степени %1").arg(deg));
    drawLegendRow(3, QColor(220, 38, 38), QString("точка кривой при t = %1 (де Кастельжо)").arg(paramT, 0, 'f', 2));
    drawLegendRow(4, QColor(156, 163, 175), "контрольная ломаная");
}
