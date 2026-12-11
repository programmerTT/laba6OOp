#include "group.h"
#include <QDebug>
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
    vec.push_back(std::move(inp));
    Fhitbox();
    setPos(Fhitbox().center().x(),Fhitbox().center().y());
}
void group:: cage(QSize AreaSize,int dx, int dy){
    for (const auto &i: vec){
        i->cage(AreaSize,dx,dy);
    }
}
bool group::in(const QPoint& p) const{
    bool in=false;
    for (const auto& i: vec){
        in  = in ||i->in(p);
    }
    return in;
}
void group::draw(QPainter &painter) const{
    painter.setBrush(Qt::NoBrush);
    if (!sel)
        painter.setPen(QPen(Qt::black));
    else painter.setPen(QPen(Qt::red));
    painter.drawRect(hitbox.center().x()-hitbox.width()/2,hitbox.center().y() -hitbox.height()/2, hitbox.width(),hitbox.height());
    for (const auto &i: vec){
        i->draw(painter);
    }
}
void group::editSize(int inpX,int inpY, QSize AreaSize){
    for (const auto &i: vec){
        i->editSize(inpX, inpY, AreaSize);
    }
}
void group::setSize(int inpx,int inpy){
    for (const auto &i: vec){
        i-> setSize( inpx, inpy);
    }
}
std::vector<std::shared_ptr<Shape>> group::ungrop(){
    return std::move(vec);
}