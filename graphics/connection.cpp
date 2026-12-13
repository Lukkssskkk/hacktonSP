#include "connection.h"
#include "mindmapnode.h"

#include <QPen>
#include <QPainter>
#include <QFontMetricsF>
#include <cmath>
#include "../design.h"
#include <QColor>
#include <QPolygonF>

Connection::Connection(MindMapNode *origem,
                       MindMapNode *destino, ResourceType resource)
    : QGraphicsLineItem(),
    m_resource(resource),
    origem(origem),
    destino(destino)
{
    // Aparência da ligação
    setPen(QPen(Design::line(), Design::lineWidth));

    // Permitir selecionar a ligação
    setFlag(QGraphicsItem::ItemIsSelectable);

    setZValue(Design::connectionZ);
    // Registrar nos dois nós
    origem->addConnection(this);
    destino->addConnection(this);

    // Atualizar posição inicial
    updatePosition();
}

Connection::~Connection()
{
    if (origem)
        origem->removeConnection(this);

    if (destino)
        destino->removeConnection(this);
}

void Connection::updatePosition()
{
    if (!origem || !destino)
        return;

    QPointF a=origem->sceneBoundingRect().center(), b=destino->sceneBoundingRect().center();
    QPointF delta=b-a;
    auto edge=[&](const QRectF &r){
        return 1.0/qMax(qAbs(delta.x())/(r.width()/2),qAbs(delta.y())/(r.height()/2));
    };
    if(delta.isNull()){setLine(QLineF(a,b));return;}
    qreal x=edge(origem->sceneBoundingRect()), y=edge(destino->sceneBoundingRect());
    if(x+y>=1){setLine(QLineF(a,a));return;}
    setLine(QLineF(a+delta*x,b-delta*y));
}
QRectF Connection::boundingRect() const {
    return QGraphicsLineItem::boundingRect().adjusted(-Design::width/2,-Design::padding*3,Design::width/2,Design::padding*3);
}
void Connection::paint(QPainter *p,const QStyleOptionGraphicsItem *,QWidget *) {
    if(line().length()==0) return;
    QColor color=isSelected()?Design::selected():Design::line();
    p->setPen(QPen(color,Design::lineWidth)); p->drawLine(line());
    QPointF u=(line().p2()-line().p1())/line().length(), n(-u.y(),u.x());
    QPointF tip=line().p2();
    QPolygonF arrow; arrow << tip << tip-u*Design::arrowSize+n*Design::arrowSize/2 << tip-u*Design::arrowSize-n*Design::arrowSize/2;
    p->setBrush(color); p->drawPolygon(arrow);
    QFont f=p->font(); f.setPointSize(Design::bodyFont); p->setFont(f);
    p->drawText(QRectF(line().center().x()-Design::width/2,line().center().y()-Design::padding*2,Design::width,Design::padding*2),Qt::AlignCenter,resourceName(m_resource));
}
