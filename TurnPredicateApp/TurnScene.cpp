#include "TurnScene.h"
#include "DraggablePoint.h"
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsLineItem>
#include <QPainter>
#include <QtMath>
#include <QVector>

TurnScene::TurnScene(QObject *parent) : QGraphicsScene(parent) {
    setSceneRect(0, 0, 800, 600);
}

void TurnScene::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        QPointF pos = event->scenePos();
        if (m_clickCount == 0) {
            addPoint("A", pos);
            m_clickCount = 1;
        } else if (m_clickCount == 1) {
            addPoint("B", pos);
            m_clickCount = 2;
        } else if (m_clickCount == 2) {
            addPoint("P", pos);
            m_clickCount = 3;
            updateGeometry();
        }
    }
    QGraphicsScene::mousePressEvent(event);
}

void TurnScene::addPoint(const QString &name, const QPointF &pos) {
    if (m_points.contains(name)) {
        removeItem(m_points[name]);
        delete m_points[name];
    }
    DraggablePoint *point = new DraggablePoint(name, pos.x(), pos.y());
    if (name == "P") {
        point->setBrush(QBrush(Qt::yellow));
    }
    addItem(point);
    m_points[name] = point;
}

void TurnScene::clearScene() {
    for (auto point : m_points.values()) {
        removeItem(point);
        delete point;
    }
    m_points.clear();

    if (m_lineItem) {
        removeItem(m_lineItem);
        delete m_lineItem;
        m_lineItem = nullptr;
    }
    m_clickCount = 0;
    m_expectedAnswer = -999;
    emit sceneCleared();
}

void TurnScene::drawBackground(QPainter *painter, const QRectF &rect) {
    painter->fillRect(rect, QColor("#f9f9f9"));
    int gridSize = 20;
    QPen pen(QColor("#e0e0e0"));
    painter->setPen(pen);

    qreal left = int(rect.left()) - (int(rect.left()) % gridSize);
    qreal top = int(rect.top()) - (int(rect.top()) % gridSize);

    QVector<QLineF> lines;
    for (qreal x = left; x < rect.right(); x += gridSize) {
        lines.append(QLineF(x, rect.top(), x, rect.bottom()));
    }
    for (qreal y = top; y < rect.bottom(); y += gridSize) {
        lines.append(QLineF(rect.left(), y, rect.right(), y));
    }
    painter->drawLines(lines);
}

void TurnScene::updateGeometry() {
    if (!m_points.contains("A") || !m_points.contains("B") || !m_points.contains("P")) return;

    QPointF pA = m_points["A"]->pos();
    QPointF pB = m_points["B"]->pos();
    QPointF pP = m_points["P"]->pos();

    if (m_lineItem) {
        removeItem(m_lineItem);
        delete m_lineItem;
        m_lineItem = nullptr;
    }

    qreal dx = pB.x() - pA.x();
    qreal dy = pB.y() - pA.y();
    qreal length = qSqrt(dx*dx + dy*dy);

    if (length > 0.001) {
        qreal ext = 2000;
        QPointF p1(pA.x() - dx / length * ext, pA.y() - dy / length * ext);
        QPointF p2(pA.x() + dx / length * ext, pA.y() + dy / length * ext);

        m_lineItem = new QGraphicsLineItem(QLineF(p1, p2));
        m_lineItem->setPen(QPen(Qt::black, 2, Qt::DashLine));
        m_lineItem->setZValue(0);
        addItem(m_lineItem);
    }

    qreal val = (pB.x() - pA.x()) * (pP.y() - pA.y()) - (pB.y() - pA.y()) * (pP.x() - pA.x());

    int result = 0;
    QColor color;

    if (qAbs(val) < 0.001) {
        result = 0;
        color = QColor(255, 215, 0, 200);
    } else if (val > 0) {
        result = -1;
        color = QColor(255, 99, 71, 200);
    } else {
        result = 1;
        color = QColor(50, 205, 50, 200);
    }

    m_points["P"]->setBrush(QBrush(color));
    emit resultUpdated(result, color);

    if (m_expectedAnswer != -999) {
        emit answerChecked(result == m_expectedAnswer, m_expectedAnswer, result);
        m_expectedAnswer = -999;
    }
}
