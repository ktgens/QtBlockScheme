#include "UmlItem.h"
#include <QPainter>
#include <QPen>
#include <QPolygonF>

UmlItem::UmlItem(UmlType type, const QString &name, const QString &description): m_type(type), m_name(name), m_description(description)
{
    setFlag(ItemIsMovable);
    setFlag(ItemIsSelectable);
    setFlag(ItemSendsGeometryChanges);
}

QRectF UmlItem::boundingRect() const
{
    if (m_type == UmlType::Class || m_type == UmlType::Interface) {
        return QRectF(0, 0, 170, 115);
    }
    return QRectF(0, 0, 150, 65);
}

void UmlItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    QRectF r = boundingRect();
    painter->setPen(QPen(isSelected() ? Qt::blue : Qt::black, 2));
    painter->setBrush(Qt::white);

    switch (m_type) {
    case UmlType::Class:
        painter->drawRect(r);
        painter->setPen(Qt::black);
        painter->drawText(QRectF(0, 0, r.width(), 28), Qt::AlignCenter, m_name);
        painter->drawLine(QPointF(0, 28), QPointF(r.width(), 28));
        painter->drawText(QRectF(6, 32, r.width() - 12, r.height() - 36),
                          Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap, m_description);
        break;

    case UmlType::Interface:
        painter->drawRect(r);
        painter->setPen(Qt::black);
        painter->drawText(QRectF(0, 2, r.width(), 16), Qt::AlignCenter, "<<interface>>");
        painter->drawText(QRectF(0, 18, r.width(), 20), Qt::AlignCenter, m_name);
        painter->drawLine(QPointF(0, 40), QPointF(r.width(), 40));
        painter->drawText(QRectF(6, 44, r.width() - 12, r.height() - 48),
                          Qt::AlignLeft | Qt::AlignTop | Qt::TextWordWrap, m_description);
        break;

    case UmlType::RoundedRect:
        painter->drawRoundedRect(r, 25, 25);
        painter->setPen(Qt::black);
        painter->drawText(r, Qt::AlignCenter, m_name);
        break;

    case UmlType::Rect:
        painter->drawRect(r);
        painter->setPen(Qt::black);
        painter->drawText(r, Qt::AlignCenter, m_name);
        break;

    case UmlType::Diamond: {
        QPolygonF diamond;
        diamond << QPointF(r.center().x(), r.top())
                << QPointF(r.right(), r.center().y())
                << QPointF(r.center().x(), r.bottom())
                << QPointF(r.left(), r.center().y());
        painter->drawPolygon(diamond);
        painter->setPen(Qt::black);
        painter->drawText(r, Qt::AlignCenter, m_name);
        break;
    }

    case UmlType::Parallelogram: {
        qreal skew = 18.0;
        QPolygonF para;
        para << QPointF(r.left() + skew, r.top())
             << QPointF(r.right(), r.top())
             << QPointF(r.right() - skew, r.bottom())
             << QPointF(r.left(), r.bottom());
        painter->drawPolygon(para);
        painter->setPen(Qt::black);
        painter->drawText(r, Qt::AlignCenter, m_name);
        break;
    }

    case UmlType::None:
        painter->setPen(isSelected() ? Qt::blue : Qt::black);
        painter->drawText(r, Qt::AlignCenter, m_name);
        break;
    }
}

QPointF UmlItem::sceneCenter() const
{
    return mapToScene(boundingRect().center());
}

void UmlItem::addLink(UmlLink *link)
{
    m_links.append(link);
}

void UmlItem::removeLink(UmlLink *link)
{
    m_links.removeOne(link);
}

QVariant UmlItem::itemChange(GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemPositionHasChanged) {
        for (UmlLink *link : m_links) {
            link->updatePosition();
        }
    }
    return QGraphicsItem::itemChange(change, value);
}

UmlLink::UmlLink(UmlItem *from, UmlItem *to)
    : m_from(from), m_to(to)
{
    setPen(QPen(Qt::black, 2));
    setZValue(-1);
    updatePosition();
}

void UmlLink::updatePosition()
{
    if (m_from && m_to) {
        setLine(QLineF(m_from->sceneCenter(), m_to->sceneCenter()));
    }
}
