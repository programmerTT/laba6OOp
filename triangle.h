#ifndef TRIANGLE_H
#define TRIANGLE_H
#include "Shape.h"
class triangle:public Shape

{
protected:
    int size =40;
public:
    triangle(int x, int y);
    bool in(const QPoint& p)const override;
    void draw(QPainter &painter)const override ;
    void cage(QSize AreaSize,int dx, int dy) override;
    void editSize(int inpx,int inpY, QSize AreaSize) override;
    void setSize(int inpx, int inpy) override ;
};

#endif // TRIANGLE_H
