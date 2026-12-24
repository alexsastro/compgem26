#pragma once
#include <QGraphicsScene>
#include <QMap>

class DraggablePoint;
class QGraphicsLineItem;

class TurnScene : public QGraphicsScene {
    Q_OBJECT
public:
    explicit TurnScene(QObject *parent = nullptr);
    void updateGeometry();
    void clearScene();
    bool onlineMode() const { return m_onlineMode; }
    void setOnlineMode(bool mode) { m_onlineMode = mode; }
    void setExpectedAnswer(int ans) { m_expectedAnswer = ans; }
signals:
    void resultUpdated(int result, const QColor &color);
    void answerChecked(bool correct, int expected, int actual);
    void sceneCleared();
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void drawBackground(QPainter *painter, const QRectF &rect) override;
private:
    QMap<QString, DraggablePoint*> m_points;
    QGraphicsLineItem *m_lineItem = nullptr;
    int m_clickCount = 0;
    bool m_onlineMode = true;
    int m_expectedAnswer = -999;
    void addPoint(const QString &name, const QPointF &pos);
};
