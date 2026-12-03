#include "movecommand.h"
#include <QDebug>
void moveCommand::execute(Storage storage,QSize AreaSize){
    std::shared_ptr<Shape> in;
    for (int i =0; i<storage.count(); i++){
        in = storage.get(i);
        if (in->isSelected()){
        prevPos[in]=in->getPos();
        in->move(AreaSize, dx,dy);
        vec.push_back(in);
        }
    }

}
void moveCommand::unexecute(){
    for (auto i:vec){
        i->setPos(prevPos[i].x(),prevPos[i].y());

    }
}
