#ifndef TRIANGLE_H
#define TRIANGLE_H
#include "Shape.h"
class triangle:public Shape

{
protected:
    int size =40;
    double h = size * sqrt(3.0) / 2.0;

public:
    triangle(int x, int y);
    triangle()=default;
    QRectF Fhitbox() override;
    bool in(const QPoint& p)const override;
    void draw(QPainter &painter)const override ;
    void cage(QSize AreaSize,int dx, int dy) override;
    void editSize(int inpx,int inpY, QSize AreaSize) override;
    void setSize(int inpx, int inpy) override ;
    void load(const QJsonObject& obj, const ShapeFactory& factory) override;
    QJsonObject save() override;
    QString type() override {return "triangle";}
};

#endif // TRIANGLE_H
