#include "CanvasWidget.h"
#include <QPainter>
#include <QMouseEvent>
#include <QFileDialog>
#include <QProcess>
#include <QMessageBox>

CanvasWidget::CanvasWidget(QWidget *parent): QWidget(parent)
{
    setMinimumSize(600, 450);
}

CanvasWidget::~CanvasWidget()
{
    qDeleteAll(m_blocks);
}

void CanvasWidget::addBlock(BlockType type, const QString &text)
{
    QString label = text.trimmed().isEmpty() ? "smth" : text.trimmed();
    BlockItem *block = nullptr;

    switch (type) {
    case BlockType::RoundedRect:
        block = new RoundedRectBlock(QRect(50, 50, 140, 50), label);
        break;
    case BlockType::Rect:
        block = new RectBlock(QRect(50, 50, 150, 60), label);
        break;
    case BlockType::Diamond:
        block = new DiamondBlock(QRect(50, 50, 150, 80), label);
        break;
    case BlockType::Parallelogram:
        block = new ParallelogramBlock(QRect(50, 50, 160, 55), label);
        break;
    case BlockType::None:
        block = new NoneBlock(QRect(50, 50, 140, 40), label);
        break;
    }

    if (block) {
        m_blocks.append(block);
        m_selectedBlock = block;
        update();
    }
}

void CanvasWidget::setConnectMode(bool enabled)
{
    m_connectMode = enabled;
    m_connectFrom = nullptr;
    update();
}

void CanvasWidget::deleteSelected()
{
    if (!m_selectedBlock) return;

    for (int i = m_connections.size() - 1; i >= 0; --i) {
        if (m_connections[i].from == m_selectedBlock || m_connections[i].to == m_selectedBlock) {
            m_connections.removeAt(i);
        }
    }

    m_blocks.removeOne(m_selectedBlock);
    delete m_selectedBlock;
    m_selectedBlock = nullptr;
    m_connectFrom = nullptr;
    update();
}

void CanvasWidget::clearAll()
{
    m_connections.clear();
    qDeleteAll(m_blocks);
    m_blocks.clear();
    m_selectedBlock = nullptr;
    m_connectFrom = nullptr;
}

void CanvasWidget::loadFromCode()
{
    QString filePath = QFileDialog::getOpenFileName(
        this, "Выберите C-файл для cflow", "", "C файлы (*.c *.h);;Все файлы (*.*)");
    if (filePath.isEmpty()) return;

    QProcess proc;
    proc.start("cflow", {filePath});
    bool started = proc.waitForStarted(3000);

#ifdef Q_OS_WIN
    if (!started) {
        QString wslPath = filePath;
        wslPath.replace('\\', '/');
        if (wslPath.size() >= 2 && wslPath[1] == ':') {
            wslPath = QString("/mnt/%1%2").arg(wslPath[0].toLower(), wslPath.mid(2));
        }
        proc.start("wsl", {"cflow", wslPath});
        started = proc.waitForStarted(5000);
    }
#endif

    if (!started || !proc.waitForFinished(10000) || proc.exitCode() != 0) {
        QString err = QString::fromUtf8(proc.readAllStandardError()).trimmed();
        QMessageBox::warning(
            this, "Ошибка cflow",
            "Не удалось запустить cflow.\n"
            "Установите cflow (macOS: brew install cflow | Windows WSL: sudo apt install cflow).\n" + err);
        return;
    }

    QString output = QString::fromUtf8(proc.readAllStandardOutput());
    parseCflowOutput(output);
}

void CanvasWidget::parseCflowOutput(const QString &output)
{
    clearAll();

    QVector<BlockItem*> parentAtDepth;
    const QStringList lines = output.split('\n', Qt::SkipEmptyParts);
    int row = 0;

    for (const QString &rawLine : lines) {
        QString line = rawLine;
        line.remove('\r');

        int spaces = 0;
        while (spaces < line.size() && line[spaces] == ' ') {
            ++spaces;
        }
        int depth = spaces / 4;

        QString trimmed = line.trimmed();
        int cut = trimmed.indexOf('(');
        QString funcName = (cut > 0) ? trimmed.left(cut) + "()" : trimmed.section(' ', 0, 0);
        if (funcName.isEmpty()) continue;

        int x = 40 + depth * 190;
        int y = 30 + row * 80;
        row++;

        BlockItem *block = nullptr;
        if (depth == 0) {
            block = new RoundedRectBlock(QRect(x, y, 150, 50), funcName);
        } else {
            block = new RectBlock(QRect(x, y, 150, 55), funcName);
        }
        m_blocks.append(block);

        if (parentAtDepth.size() <= depth) {
            parentAtDepth.resize(depth + 1);
        }
        parentAtDepth[depth] = block;

        if (depth > 0 && parentAtDepth[depth - 1]) {
            m_connections.append({parentAtDepth[depth - 1], block});
        }
    }

    update();
}

BlockItem *CanvasWidget::blockAt(const QPoint &pos) const
{
    for (int i = m_blocks.size() - 1; i >= 0; --i) {
        if (m_blocks[i]->contains(pos)) {
            return m_blocks[i];
        }
    }
    return nullptr;
}

void CanvasWidget::paintEvent(QPaintEvent *event)
{

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);

    //лайн todo стрелочка
    painter.setPen(QPen(Qt::black, 2));
    for (const Connection &conn : m_connections) {
        painter.drawLine(conn.from->center(), conn.to->center());
    }

    for (BlockItem *block : m_blocks) {
        bool highlight = (block == m_selectedBlock || block == m_connectFrom);
        block->draw(painter, highlight);
    }
}

void CanvasWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton) return;

    BlockItem *clicked = blockAt(event->pos());

    if (m_connectMode) {
        if (!clicked) {
            m_connectFrom = nullptr;
        } else if (!m_connectFrom) {
            m_connectFrom = clicked;
        } else if (m_connectFrom != clicked) {
            m_connections.append({m_connectFrom, clicked});
            m_connectFrom = nullptr;
        }
        update();
        return;
    }

    m_selectedBlock = clicked;
    if (m_selectedBlock) {
        m_dragging = true;
        m_lastMousePos = event->pos();
    }
    update();
}

void CanvasWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging && m_selectedBlock) {
        m_selectedBlock->moveBy(event->pos() - m_lastMousePos);
        m_lastMousePos = event->pos();
        update();
    }
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent *event)
{
    m_dragging = false;
}
