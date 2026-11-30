#include "BlockItem.h"
#include <QPolygon>

BlockItem::BlockItem(const QRect &rect, const QString &text)
    : m_rect(rect), m_text(text)
{
}

void RoundedRectBlock::draw(QPainter &painter, bool selected) const
{
    painter.setPen(QPen(selected ? Qt::blue : Qt::black, 2));
    painter.setBrush(Qt::white);
    painter.drawRoundedRect(m_rect, 25, 25);
    painter.setPen(Qt::black);
    painter.drawText(m_rect, Qt::AlignCenter, m_text);
}

void RectBlock::draw(QPainter &painter, bool selected) const
{
    painter.setPen(QPen(selected ? Qt::blue : Qt::black, 2));
    painter.setBrush(Qt::white);
    painter.drawRect(m_rect);
    painter.setPen(Qt::black);
    painter.drawText(m_rect, Qt::AlignCenter, m_text);
}

void DiamondBlock::draw(QPainter &painter, bool selected) const
{
    painter.setPen(QPen(selected ? Qt::blue : Qt::black, 2));
    painter.setBrush(Qt::white);
    QPolygon diamond;
    diamond << QPoint(m_rect.center().x(), m_rect.top())
            << QPoint(m_rect.right(), m_rect.center().y())
            << QPoint(m_rect.center().x(), m_rect.bottom())
            << QPoint(m_rect.left(), m_rect.center().y());
    painter.drawPolygon(diamond);
    painter.setPen(Qt::black);
    painter.drawText(m_rect, Qt::AlignCenter, m_text);
}

void ParallelogramBlock::draw(QPainter &painter, bool selected) const
{
    painter.setPen(QPen(selected ? Qt::blue : Qt::black, 2));
    painter.setBrush(Qt::white);
    int skew = 18;
    QPolygon para;
    para << QPoint(m_rect.left() + skew, m_rect.top())
         << QPoint(m_rect.right(), m_rect.top())
         << QPoint(m_rect.right() - skew, m_rect.bottom())
         << QPoint(m_rect.left(), m_rect.bottom());
    painter.drawPolygon(para);
    painter.setPen(Qt::black);
    painter.drawText(m_rect, Qt::AlignCenter, m_text);
}

void NoneBlock::draw(QPainter &painter, bool selected) const
{
    painter.setPen(selected ? Qt::blue : Qt::black);
    painter.drawText(m_rect, Qt::AlignCenter, m_text);
}
