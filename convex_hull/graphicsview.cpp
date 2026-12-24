#include "graphicsview.h"
#include <QMouseEvent>
#include <QPainter>
#include <QGraphicsSceneMouseEvent>
#include <QPolygonF>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <algorithm>

PointItem::PointItem(qreal x, qreal y, QGraphicsView *view)
    : QGraphicsEllipseItem(-4, -4, 8, 8), m_view(view)
{
    setPos(x, y);
    setBrush(QBrush(QColor(50, 100, 200)));
    setPen(QPen(Qt::black, 1));
    setFlag(QGraphicsItem::ItemIsMovable, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
    setZValue(10);
}

QVariant PointItem::itemChange(GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemPositionChange && scene()) {
                                                 
        GraphicsView *gv = qobject_cast<GraphicsView*>(m_view);
        if (gv) {
            QMetaObject::invokeMethod(gv, "buildHull", Qt::QueuedConnection);
        }
    }
    return QGraphicsEllipseItem::itemChange(change, value);
}

void PointItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    if (isHullPoint) {
        setBrush(QBrush(Qt::white));
        setPen(QPen(QColor(0, 150, 0), 2));
        setRect(-6, -6, 12, 12);
    } else {
        setBrush(QBrush(QColor(50, 100, 200)));
        setPen(QPen(Qt::black, 1));
        setRect(-4, -4, 8, 8);
    }
    QGraphicsEllipseItem::paint(painter, option, widget);
}

GraphicsView::GraphicsView(QWidget *parent) : QGraphicsView(parent)
{
    m_scene = new QGraphicsScene(this);
    setScene(m_scene);
    setRenderHint(QPainter::Antialiasing);
    setDragMode(QGraphicsView::NoDrag);
    setBackgroundBrush(QBrush(Qt::white));
}

void GraphicsView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QPointF scenePos = mapToScene(event->pos());
        if (!itemAt(event->pos())) {
            PointItem *p = new PointItem(scenePos.x(), scenePos.y(), this);
            m_scene->addItem(p);
            m_points.append(p);
            buildHull();
        }
    }
    QGraphicsView::mousePressEvent(event);
}

void GraphicsView::buildHull()
{
    if (m_hullPolygon) {
        m_scene->removeItem(m_hullPolygon);
        delete m_hullPolygon;
        m_hullPolygon = nullptr;
    }

    for (auto p : m_points) {
        p->isHullPoint = false;
        p->update();
    }

    if (m_points.size() < 3)
        return;

    QList<QPointF> pts;
    for (auto p : m_points)
        pts.append(p->pos());

    std::sort(pts.begin(), pts.end(), [](const QPointF &a, const QPointF &b) {
        return (a.x() < b.x()) || (a.x() == b.x() && a.y() < b.y());
    });

    QList<QPointF> uniquePts;
    for (const QPointF &p : pts) {
        if (uniquePts.isEmpty() ||
            qAbs(p.x() - uniquePts.last().x()) > 1e-9 ||
            qAbs(p.y() - uniquePts.last().y()) > 1e-9)
        {
            uniquePts.append(p);
        }
    }

    if (uniquePts.size() < 3)
        return;

    auto cross = [](const QPointF &o, const QPointF &a, const QPointF &b) {
        return (a.x() - o.x()) * (b.y() - o.y()) - (a.y() - o.y()) * (b.x() - o.x());
    };

    QList<QPointF> lower;
    for (const QPointF &p : uniquePts) {
        while (lower.size() >= 2 && cross(lower[lower.size()-2], lower.last(), p) <= 0)
            lower.removeLast();
        lower.append(p);
    }

    QList<QPointF> upper;
    for (int i = uniquePts.size() - 1; i >= 0; --i) {
        const QPointF &p = uniquePts[i];
        while (upper.size() >= 2 && cross(upper[upper.size()-2], upper.last(), p) <= 0)
            upper.removeLast();
        upper.append(p);
    }

    lower.removeLast();
    upper.removeLast();
    QList<QPointF> hullList = lower + upper;

    if (hullList.size() < 3)
        return;

    QVector<QPointF> hullVec;
    hullVec.reserve(hullList.size());
    for (const QPointF &p : hullList)
        hullVec.append(p);

    QPolygonF poly(hullVec);
    m_hullPolygon = m_scene->addPolygon(poly,
                                        QPen(QColor(0, 150, 0), 2),
                                        QBrush(QColor(0, 150, 0, 50)));
    m_hullPolygon->setZValue(-1);

    for (auto p : m_points) {
        for (const QPointF &hp : hullList) {
            if (qAbs(p->pos().x() - hp.x()) < 0.1 && qAbs(p->pos().y() - hp.y()) < 0.1) {
                p->isHullPoint = true;
                p->update();
                break;
            }
        }
    }
}
