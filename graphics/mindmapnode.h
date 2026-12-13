#ifndef MINDMAPNODE_H
#define MINDMAPNODE_H

#include "../resources/resource.h"
#include <QGraphicsObject>
#include <QColor>
#include <QList>

class Connection;

class MindMapNode : public QGraphicsObject
{
    Q_OBJECT

public:
    explicit MindMapNode(const QString &title,
                         const QColor &color,
                         QGraphicsItem *parent = nullptr);

    ~MindMapNode() override;
    QRectF boundingRect() const override;
    void paint(QPainter *painter,
               const QStyleOptionGraphicsItem *option,
               QWidget *widget = nullptr) override;

    void addConnection(Connection *connection);
    void removeConnection(Connection *connection);
    void updateConnections();

    QString title() const;
    void setTitle(const QString &title);

    void addConsumption(ResourceType type, double amount);
    void addProduction(ResourceType type, double amount);

    QList<Resource> consumption() const;
    QList<Resource> production() const;

signals:
    void clicked(MindMapNode *node);

protected:
    QVariant itemChange(GraphicsItemChange change,
                        const QVariant &value) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event) override;

private:
    QString m_title;
    QColor m_color;
    QList<Connection *> m_connections;

    QList<Resource> m_consumption;
    QList<Resource> m_production;
};

#endif // MINDMAPNODE_H
