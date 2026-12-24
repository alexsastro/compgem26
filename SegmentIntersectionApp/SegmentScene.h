#pragma once
#include <QGraphicsScene>
#include <QMap>

class DraggablePoint;
class QGraphicsLineItem;
class QGraphicsEllipseItem;
class QGraphicsSimpleTextItem;

class SegmentScene : public QGraphicsScene {
    Q_OBJECT
public:
    explicit SegmentScene(QObject *parent = nullptr);
    void updateGeometry(bool force = false);
    void clearScene();
    bool onlineMode() const { return m_onlineMode; }
    void setOnlineMode(bool mode) { m_onlineMode = mode; }

signals:
    void resultUpdated(const QString &text, const QColor &color);
    void sceneCleared();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void drawBackground(QPainter *painter, const QRectF &rect) override;
    void drawForeground(QPainter *painter, const QRectF &rect) override;

private:
    QMap<QString, DraggablePoint*> m_points;
    int m_clickCount = 0;
    bool m_onlineMode = true;
    
    QGraphicsLineItem *m_lineAB = nullptr;
    QGraphicsLineItem *m_lineCD = nullptr;
    QGraphicsEllipseItem *m_intersectDot = nullptr;
    QGraphicsSimpleTextItem *m_intersectText = nullptr;
    QGraphicsLineItem *m_overlapLine = nullptr;

    void addPoint(const QString &name, const QPointF &pos);
    void initGraphicsItems();
    double cross(const QPointF &a, const QPointF &b, const QPointF &c);
    bool onSegment(const QPointF &p, const QPointF &q, const QPointF &r);
};
