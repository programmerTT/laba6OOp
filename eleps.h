#ifndef ELEPS_H
#define ELEPS_H
#include <QPainter>
#include <QPoint>
#include "shape.h"

class eleps: public Shape
{
private:
    int radx=20, rady=20;


public:
    eleps(int x, int y);
    eleps()=default;
    void cage(QSize AreaSize,int dx, int dy) override;
    QRectF Fhitbox() override;
    bool in(const QPoint& pt) const override;
    void draw(QPainter& painter) const override;
    void editSize(int inpX,int inpY, QSize AreaSize) override;
    void setSize(int inpx, int inpy) override;
    void load(const QJsonObject& obj, const ShapeFactory& factory) override;
    QJsonObject save() override;
    QString type() override {return "eleps";}
};

#endif // ELEPS_H
