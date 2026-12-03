#ifndef GROUP_H
#define GROUP_H
#include "Shape.h"
#include "storage.h"
#include <vector>
class group:public Shape{
protected:
    std::vector<std::shared_ptr<Shape>> vec;
public:
    group();
    void cage(QSize AreaSize,QPoint central)override;
    bool in(const QPoint& p) const override;
    void draw(QPainter &painter) const override;
    void editSize(int inpX,int inpY, QSize AreaSize)override;
    void setSize(int inpx,int inpy)override;
    void add(std::shared_ptr<Shape> inp){vec.push_back(inp);}
    std::vector<std::shared_ptr<Shape>> ungrop();
};

#endif // GROUP_H
