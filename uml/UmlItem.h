#pragma once

#include <QGraphicsItem>
#include <QGraphicsLineItem>
#include <QVector>
#include <QString>

enum class UmlType
{
    Class,
    Interface,
    RoundedRect,
    Rect,
    Diamond,
    Parallelogram,
    None
};

class UmlLink;

class UmlItem : public QGraphicsItem
{
public:
    UmlItem(UmlType type, const QString &name, const QString &description);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    QPointF sceneCenter() const;
    void addLink(UmlLink *link);
    void removeLink(UmlLink *link);
    QVector<UmlLink*> links() const { return m_links; }

protected:
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) override;

private:
    UmlType m_type;
    QString m_name;
    QString m_description;
    QVector<UmlLink*> m_links;
};

class UmlLink : public QGraphicsLineItem
{
public:
    UmlLink(UmlItem *from, UmlItem *to);

    void updatePosition();
    UmlItem *fromItem() const { return m_from; }
    UmlItem *toItem() const { return m_to; }

private:
    UmlItem *m_from;
    UmlItem *m_to;
};
