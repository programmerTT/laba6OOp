#include "group.h"
#include <QDebug>
group::group():Shape() {
}
void group::add(std::shared_ptr<Shape> inp){
    QPoint inpPos = inp->getPos();
    xCent.push_back(inpPos.x());
    yCent.push_back(inpPos.y());
    int e=0,r=0;
    for (int i:xCent){
        e+=i;
    }
    for (int i:yCent){
        r+=i;
    }
    this->setPos(e/xCent.size(),r/xCent.size());
    qDebug()<<e<<r;
    vec.push_back(inp);
}
void group:: cage(QSize AreaSize,int dx, int dy){
    for (const auto &i: vec){
        qDebug()<<"хуй";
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