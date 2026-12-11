#include "storage.h"

Storage::Storage() {}
Storage::~Storage(){list.clear();}
void Storage::remove(){
    list.clear();
}

std::shared_ptr<Shape> Storage::extract(int i){
    auto a = std::move(list[i]);
    list.erase(list.begin()+i );
    return a;
}

std::shared_ptr<Shape> Storage::topAt(const QPoint& p) const {
    for (int i = list.size() - 1; i >= 0; --i)
        if (list[i]->in(p)) return list[i];
    return nullptr;
}


void Storage::add(std::shared_ptr<Shape> obj){
    if (obj !=nullptr){ list.append(obj);}
}
int Storage::count(){
    return list.size();
}

std::shared_ptr<Shape> Storage::get(int indx) const{
    return list[indx];
}
void Storage::removeAllSelect(){
    list.removeIf([](const std::shared_ptr<Shape>& p) {
        return p->isSelected();
    });

}
void Storage::UnSelect() {
    for (const auto& s : list) s->setsel(false);
}