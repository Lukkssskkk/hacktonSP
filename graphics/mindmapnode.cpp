#include "mindmapnode.h"
#include "connection.h"
#include "../design.h"
#include <QDialog>
#include <QFormLayout>
#include <QDoubleSpinBox>
#include <QDialogButtonBox>

#include <QPainter>
#include <QGraphicsSceneMouseEvent>
#include <QInputDialog>
#include <QLineEdit>
#include <QStringList>

MindMapNode::MindMapNode(const QString &title,
                         const QColor &color,
                         QGraphicsItem *parent)
    : QGraphicsObject(parent),
      m_title(title),
      m_color(color)
{
    setFlags(ItemIsMovable |
             ItemIsSelectable |
             ItemIsFocusable |
             ItemSendsGeometryChanges);
    setZValue(Design::nodeZ);
}

QRectF MindMapNode::boundingRect() const
{
    return QRectF(-Design::width/2, -Design::height/2, Design::width, Design::height).adjusted(-Design::selectedBorder, -Design::selectedBorder, Design::selectedBorder, Design::selectedBorder);
}

void MindMapNode::paint(QPainter *painter,
                        const QStyleOptionGraphicsItem *,
                        QWidget *)
{
    painter->setRenderHint(QPainter::Antialiasing);

    const QRectF r(-Design::width/2,-Design::height/2,Design::width,Design::height);
    QPen outline(isSelected() ? Design::selected() : m_color.darker(Design::darkening));
    outline.setWidth(isSelected() ? Design::selectedBorder : Design::border);
    painter->setPen(outline);
    painter->setBrush(m_color);
    painter->drawRoundedRect(r, Design::radius, Design::radius);
    painter->setPen(Design::text());
    QFont font = painter->font();
    font.setBold(true); font.setPointSize(Design::titleFont); painter->setFont(font);
    QRectF inner = r.adjusted(Design::padding,Design::padding,-Design::padding,-Design::padding);
    painter->drawText(QRectF(inner.left(),inner.top(),inner.width(),40), Qt::AlignCenter|Qt::TextWordWrap,m_title);
    font.setBold(false); font.setPointSize(Design::bodyFont); painter->setFont(font);
    QStringList lines;
    for (const auto &v : m_consumption) lines << QString("−%1 %2 %3").arg(v.amount).arg(resourceUnit(v.type),resourceName(v.type));
    for (const auto &v : m_production) lines << QString("+%1 %2 %3").arg(v.amount).arg(resourceUnit(v.type),resourceName(v.type));
    painter->drawText(inner.adjusted(0,45,0,0),Qt::AlignTop|Qt::AlignLeft|Qt::TextWordWrap,lines.join("\n"));
}

void MindMapNode::addConnection(Connection *connection)
{
    if (connection && !m_connections.contains(connection))
        m_connections.append(connection);
}

void MindMapNode::updateConnections()
{
    for (Connection *connection : m_connections) {
        if (connection)
            connection->updatePosition();
    }
}

QString MindMapNode::title() const
{
    return m_title;
}

void MindMapNode::setTitle(const QString &title)
{
    if (title.trimmed().isEmpty())
        return;

    m_title = title.trimmed();
    update();
}

QVariant MindMapNode::itemChange(GraphicsItemChange change,
                                 const QVariant &value)
{
    if (change == ItemPositionHasChanged)
        updateConnections();

    return QGraphicsObject::itemChange(change, value);
}

void MindMapNode::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    emit clicked(this);
    QGraphicsObject::mousePressEvent(event);
}

void MindMapNode::mouseDoubleClickEvent(QGraphicsSceneMouseEvent *event)
{
    QDialog dialog;
    dialog.setWindowTitle("Editar instalação");
    QFormLayout form(&dialog);
    QLineEdit name(m_title);
    form.addRow("Nome", &name);
    QList<QDoubleSpinBox*> inputs;
    auto add = [&](const QList<Resource>& list, const QString& prefix){
        for(const auto &r : list){
            auto *spin = new QDoubleSpinBox(&dialog);
            spin->setRange(0, 1e9); spin->setDecimals(3); spin->setValue(r.amount);
            spin->setSuffix(" " + resourceUnit(r.type));
            form.addRow(prefix + resourceName(r.type),spin); inputs.append(spin);
        }
    };
    add(m_consumption,"Consumo: "); add(m_production,"Produção: ");
    QDialogButtonBox buttons(QDialogButtonBox::Ok|QDialogButtonBox::Cancel);
    form.addRow(&buttons);
    connect(&buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
    connect(&buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
    if(dialog.exec()==QDialog::Accepted){
        setTitle(name.text()); int i=0;
        for(auto &r:m_consumption) r.amount=inputs[i++]->value();
        for(auto &r:m_production) r.amount=inputs[i++]->value();
        update();
    }
    event->accept();
}

void MindMapNode::removeConnection(Connection *connection)
{
    m_connections.removeAll(connection);
}

void MindMapNode::addConsumption(
    ResourceType type,
    double amount)
{
    m_consumption.append({type, amount});
    update();
}

void MindMapNode::addProduction(
    ResourceType type,
    double amount)
{
    m_production.append({type, amount});
    update();
}

QList<Resource> MindMapNode::consumption() const
{
    return m_consumption;
}

QList<Resource> MindMapNode::production() const
{
    return m_production;
}
MindMapNode::~MindMapNode(){ while(!m_connections.isEmpty()) delete m_connections.first(); }
