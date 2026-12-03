#include "sizecomand.h"

void sizecomand::execute(Storage storage, QSize AreaSize){
    for (int i =0; i<storage.count(); i++){
        if (storage.get(i)->isSelected()){
            storage.get(i)->editSize(dxsize,dysize, AreaSize);

            vec.push_back(storage.get(i));
        }
    }
}
void sizecomand::unexecute(){
    for (auto i :vec){
        i->setSize(-dxsize,-dysize);
    }
}
