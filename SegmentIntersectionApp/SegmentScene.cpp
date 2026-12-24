#include "SegmentScene.h"
#include "DraggablePoint.h"
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsLineItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsSimpleTextItem>
#include <QPainter>
#include <QtMath>
#include <QVector>
#include <QStringList>

const double EPS = 1e-6;

SegmentScene::SegmentScene(QObject *parent) : QGraphicsScene(parent) {
    setSceneRect(0, 0, 800, 600);
    initGraphicsItems();
}

void SegmentScene::initGraphicsItems() {
    m_lineAB = new QGraphicsLineItem();
    m_lineAB->setPen(QPen(QColor("#4a90e2"), 2));
    addItem(m_lineAB);

    m_lineCD = new QGraphicsLineItem();
    m_lineCD->setPen(QPen(QColor("#f5a623"), 2));
    addItem(m_lineCD);

    m_overlapLine = new QGraphicsLineItem();
    m_overlapLine->setPen(QPen(QColor("#d0021b"), 5, Qt::SolidLine, Qt::RoundCap));
    m_overlapLine->setZValue(4);
    addItem(m_overlapLine);

    m_intersectDot = new QGraphicsEllipseItem(-5, -5, 10, 10);
    m_intersectDot->setBrush(QBrush(QColor("#d0021b")));
    m_intersectDot->setPen(QPen(Qt::NoPen));
    m_intersectDot->setZValue(5);
    addItem(m_intersectDot);

    m_intersectText = new QGraphicsSimpleTextItem();
    m_intersectText->setBrush(QBrush(QColor("#d0021b")));
    m_intersectText->setFont(QFont("Arial", 8));
    m_intersectText->setZValue(5);
    addItem(m_intersectText);

    m_lineAB->setVisible(false);
    m_lineCD->setVisible(false);
    m_overlapLine->setVisible(false);
    m_intersectDot->setVisible(false);
    m_intersectText->setVisible(false);
}

void SegmentScene::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (event->button() == Qt::LeftButton && m_clickCount < 4) {
        QPointF pos = event->scenePos();
        QString name = QStringList{"A", "B", "C", "D"}[m_clickCount];
        addPoint(name, pos);
        m_clickCount++;
        if (m_clickCount == 4) {
            updateGeometry(true);
        }
    }
    QGraphicsScene::mousePressEvent(event);
}

void SegmentScene::addPoint(const QString &name, const QPointF &pos) {
    if (m_points.contains(name)) {
        removeItem(m_points[name]);
        delete m_points[name];
    }
    DraggablePoint *point = new DraggablePoint(name, pos.x(), pos.y());
    addItem(point);
    m_points[name] = point;
}

void SegmentScene::clearScene() {
    for (auto point : m_points.values()) {
        removeItem(point);
        delete point;
    }
    m_points.clear();
    m_clickCount = 0;
    
    m_lineAB->setVisible(false);
    m_lineCD->setVisible(false);
    m_overlapLine->setVisible(false);
    m_intersectDot->setVisible(false);
    m_intersectText->setVisible(false);
    
    emit sceneCleared();
}

void SegmentScene::drawBackground(QPainter *painter, const QRectF &rect) {
    painter->fillRect(rect, QColor("#f9f9f9"));
    int gridSize = 20;
    QPen pen(QColor("#e0e0e0"));
    painter->setPen(pen);
    QVector<QLineF> lines;
    qreal left = int(rect.left()) - (int(rect.left()) % gridSize);
    qreal top = int(rect.top()) - (int(rect.top()) % gridSize);
    for (qreal x = left; x < rect.right(); x += gridSize) lines.append(QLineF(x, rect.top(), x, rect.bottom()));
    for (qreal y = top; y < rect.bottom(); y += gridSize) lines.append(QLineF(rect.left(), y, rect.right(), y));
    painter->drawLines(lines);
}

void SegmentScene::drawForeground(QPainter *painter, const QRectF &rect) {
    Q_UNUSED(rect);
    painter->setPen(Qt::NoPen);
    
    qreal startY = sceneRect().bottom() - 80;
    qreal startX = 10;

    painter->setBrush(QBrush(QColor("#4a90e2")));
    painter->drawRect(startX, startY, 15, 15);
    painter->setPen(Qt::black);
    painter->drawText(startX + 20, startY + 13, "отрезок AB");
    
    painter->setPen(Qt::NoPen);
    painter->setBrush(QBrush(QColor("#f5a623")));
    painter->drawRect(startX, startY + 20, 15, 15);
    painter->setPen(Qt::black);
    painter->drawText(startX + 20, startY + 33, "отрезок CD");
    
    painter->setPen(Qt::NoPen);
    painter->setBrush(QBrush(QColor("#d0021b")));
    painter->drawRect(startX, startY + 40, 15, 15);
    painter->setPen(Qt::black);
    painter->drawText(startX + 20, startY + 53, "пересечение");
}

double SegmentScene::cross(const QPointF &a, const QPointF &b, const QPointF &c) {
    return (b.x() - a.x()) * (c.y() - a.y()) - (b.y() - a.y()) * (c.x() - a.x());
}

bool SegmentScene::onSegment(const QPointF &p, const QPointF &q, const QPointF &r) {
    return qMin(p.x(), r.x()) <= q.x() && q.x() <= qMax(p.x(), r.x()) &&
           qMin(p.y(), r.y()) <= q.y() && q.y() <= qMax(p.y(), r.y());
}

void SegmentScene::updateGeometry(bool force) {
    if (m_points.size() < 4 || (!m_onlineMode && !force)) return;

    QPointF pA = m_points["A"]->pos();
    QPointF pB = m_points["B"]->pos();
    QPointF pC = m_points["C"]->pos();
    QPointF pD = m_points["D"]->pos();

    m_lineAB->setLine(QLineF(pA, pB));
    m_lineAB->setVisible(true);
    m_lineCD->setLine(QLineF(pC, pD));
    m_lineCD->setVisible(true);

    m_intersectDot->setVisible(false);
    m_intersectText->setVisible(false);
    m_overlapLine->setVisible(false);

    double d1 = cross(pA, pB, pC);
    double d2 = cross(pA, pB, pD);
    double d3 = cross(pC, pD, pA);
    double d4 = cross(pC, pD, pB);

    bool intersect = false;
    QPointF intersectPoint;

    if (((d1 > EPS && d2 < -EPS) || (d1 < -EPS && d2 > EPS)) &&
        ((d3 > EPS && d4 < -EPS) || (d3 < -EPS && d4 > EPS))) {
        
        double a1 = pB.y() - pA.y();
        double b1 = pA.x() - pB.x();
        double c1 = a1 * pA.x() + b1 * pA.y();
        double a2 = pD.y() - pC.y();
        double b2 = pC.x() - pD.x();
        double c2 = a2 * pC.x() + b2 * pC.y();
        double det = a1 * b2 - a2 * b1;
        
        if (qAbs(det) > EPS) {
            intersectPoint = QPointF((b2 * c1 - b1 * c2) / det, (a1 * c2 - a2 * c1) / det);
            intersect = true;
        }
    } else {
        if (qAbs(d1) < EPS && onSegment(pA, pC, pB)) { intersectPoint = pC; intersect = true; }
        else if (qAbs(d2) < EPS && onSegment(pA, pD, pB)) { intersectPoint = pD; intersect = true; }
        else if (qAbs(d3) < EPS && onSegment(pC, pA, pD)) { intersectPoint = pA; intersect = true; }
        else if (qAbs(d4) < EPS && onSegment(pC, pB, pD)) { intersectPoint = pB; intersect = true; }
        
        if (qAbs(d1) < EPS && qAbs(d2) < EPS) {
            double overlapMinX = qMax(qMin(pA.x(), pB.x()), qMin(pC.x(), pD.x()));
            double overlapMaxX = qMin(qMax(pA.x(), pB.x()), qMax(pC.x(), pD.x()));
            
            if (overlapMinX <= overlapMaxX) {
                QPointF p1, p2;
                double dx = pB.x() - pA.x();
                if (qAbs(dx) > EPS) {
                    double k = (pB.y() - pA.y()) / dx;
                    double b = pA.y() - k * pA.x();
                    p1 = QPointF(overlapMinX, k * overlapMinX + b);
                    p2 = QPointF(overlapMaxX, k * overlapMaxX + b);
                } else {
                    double overlapMinY = qMax(qMin(pA.y(), pB.y()), qMin(pC.y(), pD.y()));
                    double overlapMaxY = qMin(qMax(pA.y(), pB.y()), qMax(pC.y(), pD.y()));
                    p1 = QPointF(pA.x(), overlapMinY);
                    p2 = QPointF(pA.x(), overlapMaxY);
                }
                
                if (QLineF(p1, p2).length() > EPS) {
                    m_overlapLine->setLine(QLineF(p1, p2));
                    m_overlapLine->setVisible(true);
                    emit resultUpdated("Результат: Наложение (отрезок)", QColor("#d0021b"));
                    return;
                }
            }
        }
    }

    if (intersect) {
        m_intersectDot->setPos(intersectPoint);
        m_intersectDot->setVisible(true);
        
        m_intersectText->setText(QString("(%1; %2)").arg(qRound(intersectPoint.x())).arg(qRound(intersectPoint.y())));
        m_intersectText->setPos(intersectPoint.x() + 8, intersectPoint.y() - 18);
        m_intersectText->setVisible(true);
        
        emit resultUpdated(m_intersectText->text(), QColor("#d0021b"));
    } else {
        emit resultUpdated("Результат: Нет пересечения", QColor("#666"));
    }
}
