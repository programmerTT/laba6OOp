#ifndef GROUP_H
#define GROUP_H
#include "Shape.h"
#include "storage.h"
#include <vector>
class group:public Shape{
protected:
    std::vector<std::shared_ptr<Shape>> vec;
    std::vector<int> xCent;
    std::vector<int> yCent;
public:
    group();
    void cage(QSize AreaSize,int dx, int dy)override;
    bool in(const QPoint& p) const override;
    void draw(QPainter &painter) const override;
    void editSize(int inpX,int inpY, QSize AreaSize)override;
    void setSize(int inpx,int inpy)override;
    void add(std::shared_ptr<Shape> inp);
    std::vector<std::shared_ptr<Shape>> ungrop();
};

#endif // GROUP_H
