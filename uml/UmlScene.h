#pragma once

#include <QGraphicsScene>
#include "UmlItem.h"

class UmlScene : public QGraphicsScene
{
public:
    explicit UmlScene(QObject *parent = nullptr);

public slots:
    void addUmlItem(UmlType type, const QString &name, const QString &description);
    void setConnectMode(bool enabled);
    void deleteSelected();
    void loadFromCflow();
    void loadFromCode();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    bool m_connectMode = false;
    UmlItem *m_connectFrom = nullptr;
};
