#include "group.h"
#include <QDebug>
#include <QJsonArray>
group::group():Shape() {
}
QRectF group::Fhitbox(){
    QRectF res;
    for (size_t i ={} ; i<vec.size(); i++){
        res = res.united(vec[i]->Fhitbox());
    }
    hitbox = res;
    return res;
}
void group::add(std::shared_ptr<Shape> inp){
    inp -> setsel(false);
    vec.insert(vec.begin(), inp);
    Fhitbox();
    setPos(hitbox.center().x(),hitbox.center().y());
}
void group::cage(QSize AreaSize, int dx, int dy)
{
    double minDx = -hitbox.left();
    double maxDx = AreaSize.width() - hitbox.right()-1;

    double minDy = -hitbox.top();
    double maxDy = AreaSize.height() - hitbox.bottom()-1;

    if (minDx > maxDx || minDy > maxDy) {
        return;
    }
    int moveX = std::clamp(dx,static_cast<int>(std::ceil(minDx)),static_cast<int>(std::floor(maxDx)));
    int moveY = std::clamp(dy,static_cast<int>(std::ceil(minDy)),static_cast<int>(std::floor(maxDy)));
    for (const auto& shape : vec) {
        shape->cage(AreaSize, moveX, moveY);
    }
    Fhitbox();
}
bool group::in(const QPoint& p) const{
    bool in=false;
    for (const auto& i: vec){
        in  = in ||i->in(p);
    }
    return in;
}
void group::draw(QPainter &painter) const{
    for (const auto &i: vec){
        i->draw(painter);
    }
    if (!sel)
        painter.setPen(QPen(Qt::black));
    else painter.setPen(QPen(Qt::red));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(hitbox.center().x()-hitbox.width()/2,hitbox.center().y() -hitbox.height()/2, hitbox.width(),hitbox.height());
}
void group::editSize(int inpX,int inpY, QSize AreaSize){
    for (const auto &i: vec){
        i->editSize(inpX, inpY, AreaSize);
    }
    Fhitbox();
}
void group::setSize(int inpx,int inpy){
    for (const auto &i: vec){
        i-> setSize( inpx, inpy);
    }
}
std::vector<std::shared_ptr<Shape>> group::ungrop(){
    std::vector<std::shared_ptr<Shape>> a = vec;
    vec.clear();
    return a;
}
QJsonObject group::save(){
    QJsonObject shape;
    QJsonArray shapes;
    shape["type"] = "group";
    for (auto& i :vec){
        shapes.append(i->save());
    }
    shape ["shapes"] = shapes;
    return shape;
}
void group::load(const QJsonObject& obj, const ShapeFactory& factory){

    QJsonArray children = obj["shapes"].toArray();

    for (const auto& value : children) {
        auto child = factory.createShape(value.toObject());
        if (child)
            add(std::move(child));
    }

}