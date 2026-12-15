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

QRectF triangle::Fhitbox()
{
    QPoint p1(x, y - 2 * h / 3);
    QPoint p2(x - size / 2, y + h / 3);
    QPoint p3(x + size / 2, y + h / 3);
    qreal minX = std::min({p1.x(), p2.x(), p3.x()});
    qreal maxX = std::max({p1.x(), p2.x(), p3.x()});

    qreal minY = std::min({p1.y(), p2.y(), p3.y()});
    qreal maxY = std::max({p1.y(), p2.y(), p3.y()});

    return QRectF(
        QPointF(minX, minY),
        QPointF(maxX, maxY)
        );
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
    QPoint p1(x, y - 2 * h / 3);
    QPoint p2(x - size / 2, y + h / 3);
    QPoint p3(x + size / 2, y + h / 3);
    QPolygon triangle;
    triangle << p1 << p2 << p3;

    painter.drawPolygon(triangle);

}
void triangle::cage(QSize AreaSize,int dx, int dy) {
    int h = size * sqrt(3.0) / 2.0;

    const int minX = size / 2;
    const int maxX = AreaSize.width() - 1 - size / 2;

    const int minY = 2 * h / 3;
    const int maxY = AreaSize.height() - 1 - h / 3;

    x = std::clamp(x+dx, minX, maxX);
    y = std::clamp(y+dy, minY, maxY);
}

void triangle::editSize(int inpx,int inpy, QSize AreaSize) {
    if (std::max(inpx,inpy) !=0)
    {
        size = std::max(1, size + std::max(inpx,inpy));
        cage(AreaSize, x, y);
    }else{
        size = std::max(1, size + std::min(inpx,inpy));
        cage(AreaSize,0,0);
    }
}

void triangle::setSize(int inpx, int inpy) {
    size = std::max(1, std::max(inpx,inpy));
}
QJsonObject triangle::save(){
    QJsonObject file;
    file ["type"] = "triangle";
    file ["x"] = x;
    file ["y"] = y;
    file ["size"] = size;
    file ["pen"] = pen.color().name();
    file ["brush"] = bruh.color().name();
    return file;
}
void triangle::load(const QJsonObject& obj, const ShapeFactory& factory){
    x = obj["x"].toInt();
    y = obj["y"].toInt();

    size = obj["size"].toInt();

    pen.setColor(QColor(obj["pen"].toString()));
    bruh.setColor(QColor(obj["brush"].toString()));
}