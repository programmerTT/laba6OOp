#include "eleps.h"
#include <algorithm>
#include <qDebug>
eleps::eleps(int x, int y): Shape(x,y) {};

bool eleps::in(const QPoint& pt) const{
    int dx = pt.x()-x;
    int dy = pt.y()-y;
    return (dx*dx + dy*dy) <(radx*rady);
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
void eleps::cage(QSize AreaSize, QPoint central){
    const int maxX = std::max(radx , AreaSize.width()  - 1 - radx );
    const int maxY = std::max(rady , AreaSize.height() - 1 - rady );
    x =( std::clamp(central.x(), radx, maxX));
    y =( std::clamp(central.y(), rady, maxY));
}

void eleps::editSize(int inpX,int inpY, QSize AreaSize){
    radx = radx+inpX;
    rady = rady+inpY;
    cage(AreaSize,QPoint( x,y));
}
void eleps::setSize(int inpx,int inpy){
    radx+=inpx;
    rady += inpy;
}