#ifndef GRAPHICSVIEW_H
#define GRAPHICSVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QList>
#include <QPointF>

class PointItem : public QGraphicsEllipseItem
{
public:
    PointItem(qreal x, qreal y, QGraphicsView *view);
    bool isHullPoint = false;
    QGraphicsView *m_view;

protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
};

class GraphicsView : public QGraphicsView
{
    Q_OBJECT

public:
    explicit GraphicsView(QWidget *parent = nullptr);
    void buildHull();

protected:
    void mousePressEvent(QMouseEvent *event) override;

private:
    QGraphicsScene *m_scene;
    QGraphicsPolygonItem *m_hullPolygon = nullptr;
    QList<PointItem*> m_points;
};

#endif                  
