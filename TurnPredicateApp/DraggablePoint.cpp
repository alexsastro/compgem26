#include "DraggablePoint.h"
#include "TurnScene.h"
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QPen>
#include <QBrush>
#include <QFont>

DraggablePoint::DraggablePoint(const QString &name, qreal x, qreal y, qreal radius, QGraphicsItem *parent)
    : QGraphicsEllipseItem(-radius, -radius, 2 * radius, 2 * radius, parent), m_name(name) {
    setPos(x, y);
    setBrush(QBrush(QColor("#4a90e2")));
    setPen(QPen(Qt::black, 2));
    setFlag(QGraphicsItem::ItemIsMovable, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
    setZValue(10);

    auto label = new QGraphicsSimpleTextItem(name, this);
    label->setPos(radius + 2, -radius - 15);
    label->setBrush(QBrush(Qt::black));
    label->setFont(QFont("Arial", 10, QFont::Bold));
}

QVariant DraggablePoint::itemChange(GraphicsItemChange change, const QVariant &value) {
    if (change == ItemPositionHasChanged) {
        if (scene()) {
            TurnScene *ts = qobject_cast<TurnScene*>(scene());
            if (ts && ts->onlineMode()) {
                ts->updateGeometry();
            }
        }
    }
    return QGraphicsEllipseItem::itemChange(change, value);
}
