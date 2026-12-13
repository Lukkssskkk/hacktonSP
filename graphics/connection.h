#ifndef CONNECTION_H
#define CONNECTION_H

#include <QGraphicsLineItem>
#include "../resources/resource.h"

class MindMapNode;

class Connection : public QGraphicsLineItem
{
public:
    Connection(MindMapNode *origem, MindMapNode *destino, ResourceType resource);
    ~Connection() override;

    void updatePosition();
    QRectF boundingRect() const override;
    void paint(QPainter *, const QStyleOptionGraphicsItem *, QWidget *) override;

private:
    ResourceType m_resource;
    MindMapNode *origem;
    MindMapNode *destino;
};

#endif
