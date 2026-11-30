#pragma once

#include <QPainter>
#include <QRect>
#include <QString>

class BlockItem
{
public:
    BlockItem(const QRect &rect, const QString &text);
    virtual ~BlockItem() = default;

    virtual void draw(QPainter &painter, bool selected) const = 0;

    bool contains(const QPoint &point) const { return m_rect.contains(point); }
    void moveBy(const QPoint &delta) { m_rect.translate(delta); }
    QPoint center() const { return m_rect.center(); }

protected:
    QRect m_rect;
    QString m_text;
};

class RoundedRectBlock : public BlockItem
{
public:
    using BlockItem::BlockItem;
    void draw(QPainter &painter, bool selected) const override;
};

class RectBlock : public BlockItem
{
public:
    using BlockItem::BlockItem;
    void draw(QPainter &painter, bool selected) const override;
};

class DiamondBlock : public BlockItem
{
public:
    using BlockItem::BlockItem;
    void draw(QPainter &painter, bool selected) const override;
};

class ParallelogramBlock : public BlockItem
{
public:
    using BlockItem::BlockItem;
    void draw(QPainter &painter, bool selected) const override;
};

class NoneBlock : public BlockItem
{
public:
    using BlockItem::BlockItem;
    void draw(QPainter &painter, bool selected) const override;
};
