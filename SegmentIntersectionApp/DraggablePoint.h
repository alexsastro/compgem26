#pragma once
#include <QGraphicsEllipseItem>

class DraggablePoint : public QGraphicsEllipseItem {
public:
    DraggablePoint(const QString &name, qreal x, qreal y, qreal radius = 6.0, QGraphicsItem *parent = nullptr);
    QString name() const { return m_name; }
protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;
private:
    QString m_name;
};
