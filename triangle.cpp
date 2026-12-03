#include "triangle.h"
triangle::triangle(int x, int y): Shape(x,y) {}

bool triangle::in(const QPoint& pt) const {
    double dx = pt.x() - x;
    double dy = pt.y() - y;

    double h = size * sqrt(3.0) / 2.0;

    return dy >= -2.0 * h / 3.0 &&
           dy <= h / 3.0 + dx / sqrt(3.0) &&
           dy <= h / 3.0 - dx / sqrt(3.0);
}
void triangle::draw(QPainter& painter) const {
    painter.setRenderHint(QPainter::Antialiasing); //сглаживание

    if (sel){
        painter.setPen(QPen(Qt::red, 2));
        painter.setBrush(QBrush(QColor(255,200,200)));
    }
    else {
        painter.setPen(pen);
        painter.setBrush(bruh);

    }
    double h = size * sqrt(3.0) / 2.0;
    QPoint p1(x, y - 2 * h / 3);
    QPoint p2(x - size / 2, y + h / 3);
    QPoint p3(x + size / 2, y + h / 3);

    QPolygon triangle;
    triangle << p1 << p2 << p3;

    painter.drawPolygon(triangle);

}
void triangle::cage(QSize AreaSize, QPoint central) {
    int h = size * sqrt(3.0) / 2.0;

    const int minX = size / 2;
    const int maxX = AreaSize.width() - 1 - size / 2;

    const int minY = 2 * h / 3;
    const int maxY = AreaSize.height() - 1 - h / 3;

    x = std::clamp(central.x(), minX, maxX);
    y = std::clamp(central.y(), minY, maxY);
}

void triangle::editSize(int inpx,int inpy, QSize AreaSize) {
    if (std::max(inpx,inpy) !=0)
    {
        size = std::max(1, size + std::max(inpx,inpy));
        cage(AreaSize, QPoint(x, y));
    }else{
        size = std::max(1, size + std::min(inpx,inpy));
        cage(AreaSize, QPoint(x, y));
    }
}

void triangle::setSize(int inpx, int inpy) {
    size = std::max(1, std::max(inpx,inpy));
}