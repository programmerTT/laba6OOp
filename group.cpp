#include "group.h"

group::group():Shape() {}

void group::cage(QSize AreaSize,QPoint central){
    for (const auto &i: vec){

        i->cage(AreaSize,i->getPos()+central);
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
    for (const auto &i: vec){
        i->setsel(sel);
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