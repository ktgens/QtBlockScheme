#pragma once

#include <QWidget>
#include <QVector>
#include "BlockItem.h"

enum class BlockType
{
    RoundedRect,
    Rect,
    Diamond,
    Parallelogram,
    None
};

struct Connection
{
    BlockItem *from = nullptr;
    BlockItem *to = nullptr;
};

class CanvasWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CanvasWidget(QWidget *parent = nullptr);
    ~CanvasWidget() override;

public slots:
    void addBlock(BlockType type, const QString &text);
    void setConnectMode(bool enabled);
    void deleteSelected();
    void loadFromCode();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    BlockItem *blockAt(const QPoint &pos) const;
    void clearAll();
    void parseCflowOutput(const QString &output);

    QVector<BlockItem*> m_blocks;
    QVector<Connection> m_connections;

    BlockItem *m_selectedBlock = nullptr;
    BlockItem *m_connectFrom = nullptr;
    bool m_connectMode = false;
    bool m_dragging = false;
    QPoint m_lastMousePos;
};
