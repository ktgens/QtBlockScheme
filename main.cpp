#include <QApplication>
#include <QMainWindow>
#include <QToolBar>
#include <QAction>
#include <QComboBox>
#include <QLineEdit>
#include <QStyle>
#include <QStyleFactory>
#include "CanvasWidget.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    //для мака
    QStyle *fusion = QStyleFactory::create("Fusion");
    app.setStyle(fusion);
    app.setPalette(fusion->standardPalette());

    QMainWindow window;
    window.resize(900, 600);

    CanvasWidget *canvas = new CanvasWidget(&window);
    window.setCentralWidget(canvas);

    QToolBar *toolbar = window.addToolBar("Блоки");

    QComboBox *shapeCombo = new QComboBox(&window);
    shapeCombo->addItems({"RoundedRect", "Rect", "Diamond", "Parallelogram", "None"});
    toolbar->addWidget(shapeCombo);

    QLineEdit *textEdit = new QLineEdit(&window);
    textEdit->setPlaceholderText("Текст блока...");
    textEdit->setMaximumWidth(160);
    toolbar->addWidget(textEdit);

    toolbar->addAction("Добавить", canvas, [canvas, shapeCombo, textEdit]() {
        BlockType type = static_cast<BlockType>(shapeCombo->currentIndex());
        canvas->addBlock(type, textEdit->text());
    });

    QAction *connectAct = toolbar->addAction("Связать");
    connectAct->setCheckable(true);
    QObject::connect(connectAct, &QAction::toggled, canvas, &CanvasWidget::setConnectMode);

    toolbar->addAction("Удалить", canvas, &CanvasWidget::deleteSelected);
    toolbar->addAction("Из кода (cflow)", canvas, &CanvasWidget::loadFromCode);

    window.show();
    return app.exec();
}
