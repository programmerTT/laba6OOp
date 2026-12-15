#ifndef PAINTAREA_H
#define PAINTAREA_H
#include "Icomand.h"
#include <QWidget>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPainter>
#include "storage.h"
#include "factory.h"
#include <stack>
#include "jsonshapefactory.h"

class PaintArea : public QWidget {
    Q_OBJECT

private:
    Storage storage;
    ShapeType tool = ShapeType::Circle;

public:
    explicit PaintArea(QWidget *parent = nullptr);


public slots:
    void SetTool(ShapeType in);
    void SetColor();
    void CreateGroup();
    void UnGroup();
    bool save(QString path);
    bool load(QString name);
protected:
    std::stack<std::unique_ptr<Icomand>> history;
    void paintEvent(QPaintEvent *event) override;

    void mousePressEvent(QMouseEvent *event) override;

    void keyPressEvent(QKeyEvent *event) override;

    void resizeEvent(QResizeEvent *event) override;

};

#endif // PAINTAREA_H