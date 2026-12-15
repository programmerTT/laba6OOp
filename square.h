#ifndef SQUARE_H
#define SQUARE_H
#include <QPainter>
#include <QPoint>
#include "shape.h"
#include <QDebug>
class square : public Shape
{
protected:
    int sizex =40;
    int sizey = 40;

public:
    square(int x, int y);
    square()=default;
    QRectF Fhitbox() override;
    bool in(const QPoint& p)const override;
    void draw(QPainter &painter)const override ;
    void cage(QSize AreaSize,int dx, int dy) override;
    void editSize(int inpx,int inpy, QSize AreaSize) override;
    void setSize(int inpx, int inpy) override ;
    void load(const QJsonObject& obj, const ShapeFactory& factory) override;
    QJsonObject save() override;
    QString type() override {return "square";}
};


#endif // SQUARE_H
