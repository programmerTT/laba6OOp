#include "eleps.h"
#include <algorithm>
#include <qDebug>
eleps::eleps(int x, int y): Shape(x,y) {};

QRectF eleps::Fhitbox()
{
    return QRectF(x - radx,y - rady,2 * radx,2 * rady);
}

bool eleps::in(const QPoint& pt) const{
    if (radx <= 0 || rady <= 0) {
        return false;
    }
    double dx = double(pt.x() - x) / radx;
    double dy = double(pt.y() - y) / rady;
    return dx * dx + dy * dy <= 1.0;
}

void eleps::draw(QPainter& painter) const {
    painter.setRenderHint(QPainter::Antialiasing); //сглаживание

    if (sel){
        painter.setPen(QPen(Qt::red, 2));
        painter.setBrush(QBrush(QColor(255,200,200)));
    }
    else {
        painter.setPen(pen);
        painter.setBrush(bruh);

    }
    painter.drawEllipse(QPoint(x,y), radx,rady);

}
void eleps:: cage(QSize AreaSize,int dx, int dy){
    const int maxX = std::max(radx , AreaSize.width()  - 1 - radx );
    const int maxY = std::max(rady , AreaSize.height() - 1 - rady );
    x =( std::clamp(x+dx, radx, maxX));
    y =( std::clamp(y+dy, rady, maxY));
}

void eleps::editSize(int inpX,int inpY, QSize AreaSize){
    radx = radx+inpX;
    rady = rady+inpY;
    cage(AreaSize,0,0);
}
void eleps::setSize(int inpx,int inpy){
    radx+=inpx;
    rady += inpy;
}
QJsonObject eleps::save(){
    QJsonObject file;
    file ["type"] = "eleps";
    file ["x"] = x;
    file ["y"] = y;
    file ["rx"] = radx;
    file ["ry"] = rady;
    file ["pen"] = pen.color().name();
    file ["brush"] = bruh.color().name();
    return file;
}
void eleps::load(const QJsonObject& obj, const ShapeFactory& factory) {
    x = obj["x"].toInt();
    y = obj["y"].toInt();

    radx = obj["rx"].toInt();
    rady = obj["ry"].toInt();

    pen.setColor(QColor(obj["pen"].toString()));
    bruh.setColor(QColor(obj["brush"].toString()));
}