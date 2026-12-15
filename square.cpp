#include "square.h"
#include <algorithm>
#include <QDebug>
square::square(int x, int y): Shape(x,y){}
bool square::in(const QPoint& p) const{
    return (x- sizex/2 < p.x() && p.x()< x + sizex/2) && (y- sizey/2 < p.y() && p.y()< y + sizey/2);
}

void square::draw(QPainter& painter) const{
    if (sel){
        painter.setPen(QPen(Qt::red, 2));
        painter.setBrush(QBrush(QColor(255,200,200)));
    }
    else {
        painter.setPen(pen);
        painter.setBrush(bruh);
    }
    painter.drawRect(x-sizex/2,y-sizey/2,sizex,sizey);
}
QRectF square::Fhitbox()
{
    return QRectF(x - sizex / 2.0,y - sizey / 2.0,sizex,sizey);
}
void square::cage(QSize AreaSize,int dx, int dy){
    const int maxX = std::max(sizex / 2, AreaSize.width()  - 1 - sizex / 2);
    const int maxY = std::max(sizey / 2, AreaSize.height() - 1 - sizey / 2);
    //Для слишком маленького окна, но надеюсь не дойдет
    x = std::clamp(x+dx, sizex / 2, maxX);
    y = std::clamp(y+dy, sizey / 2, maxY);
}

void square::editSize( int inpx,int inpy,QSize AreaSize){
    sizex+=inpx;
    sizey+=inpy;
    cage(AreaSize, 0,0);
}
void square::setSize(int inpx, int inpy){
    sizex+=inpx;
    sizey+=inpy;
}
QJsonObject square::save(){
    QJsonObject file;
    file ["type"] = "square";
    file ["x"] = x;
    file ["y"] = y;
    file ["sizex"] = sizex;
    file ["sizey"] = sizey;
    file ["pen"] = pen.color().name();
    file ["brush"] = bruh.color().name();
    return file;
}
void square::load(const QJsonObject& obj, const ShapeFactory& factory){

    x = obj["x"].toInt();
    y = obj["y"].toInt();

    sizex = obj["sidex"].toInt();
    sizey = obj["sidey"].toInt();
    pen.setColor(QColor(obj["pen"].toString()));
    bruh.setColor(QColor(obj["brush"].toString()));
}