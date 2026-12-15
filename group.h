#ifndef GROUP_H
#define GROUP_H
#include "Shape.h"
#include "storage.h"
#include <vector>
class group:public Shape{
protected:
    std::vector<std::shared_ptr<Shape>> vec;
    QRectF hitbox;
public:
    group();
    QRectF Fhitbox() override;
    void cage(QSize AreaSize,int dx, int dy)override;
    bool in(const QPoint& p) const override;
    void draw(QPainter &painter) const override;
    void editSize(int inpX,int inpY, QSize AreaSize)override;
    void setSize(int inpx,int inpy)override;
    void add(std::shared_ptr<Shape> inp);
    std::vector<std::shared_ptr<Shape>> ungrop();
    void load(const QJsonObject& obj, const ShapeFactory& factory) override;
    QJsonObject save() override;
    QString type() override {return "group";}
};

#endif // GROUP_H
