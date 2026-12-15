#ifndef SHAPE_H
#define SHAPE_H
#include <QPainter>
#include <QPoint>
#include <QDebug>
#include <QJsonObject>
#include "ShapeFactory.h"
class Shape
{
protected:
    bool sel = false;
    int x,y;
    QPen pen = QPen(Qt::blue, 2);
    QBrush bruh = QBrush(Qt::cyan);
public:
    void setColor(QPen inpPen, QBrush brush){pen = inpPen; bruh = brush;}
    void setPos(int dx,int dy){x=dx;y=dy;}
    QPoint getPos(){return QPoint(x,y);}
    Shape()=default;
    Shape(int x, int y): x(x),y(y){};
    void setsel(bool sell) {sel=sell;}
    bool isSelected()const {return sel;}
    void toggsel() {sel=!sel;}
    void move(QSize AreaSize, int dx,int dy){
        cage(AreaSize,dx,dy);    }
    QPoint center() const{return QPoint(x,y);}
    virtual QRectF Fhitbox() = 0;
    virtual void cage(QSize AreaSize,int dx, int dy)=0;
    virtual bool in(const QPoint& p) const = 0;
    virtual void draw(QPainter &painter) const =0;
    virtual void editSize(int inpX,int inpY, QSize AreaSize)=0;
    virtual void setSize(int inpx,int inpy)=0;
    virtual QJsonObject save()=0;
    virtual void load(const QJsonObject& obj, const ShapeFactory& factory)=0;
    virtual QString type()=0;
};

#endif // SHAPE_H
