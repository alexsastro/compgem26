#include "DraggablePoint.h"
#include "SegmentScene.h"
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QPen>
#include <QBrush>
#include <QFont>

DraggablePoint::DraggablePoint(const QString &name, qreal x, qreal y, qreal radius, QGraphicsItem *parent)
    : QGraphicsEllipseItem(-radius, -radius, 2 * radius, 2 * radius, parent), m_name(name) {
    setPos(x, y);
    setBrush(QBrush(Qt::white));
    setPen(QPen(Qt::black, 2));
    setFlag(QGraphicsItem::ItemIsMovable, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
    setZValue(10);

    auto label = new QGraphicsSimpleTextItem(name, this);
    label->setPos(radius + 2, -radius - 15);
    label->setBrush(QBrush(QColor("#4a90e2")));
    label->setFont(QFont("Arial", 9, QFont::Bold));
}

QVariant DraggablePoint::itemChange(GraphicsItemChange change, const QVariant &value) {
    if (change == ItemPositionHasChanged) {
        if (scene()) {
            SegmentScene *ss = qobject_cast<SegmentScene*>(scene());
            if (ss && ss->onlineMode()) {
                ss->updateGeometry();
            }
        }
    }
    return QGraphicsEllipseItem::itemChange(change, value);
}
