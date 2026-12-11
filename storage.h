#ifndef STORAGE_H
#define STORAGE_H

#include "shape.h"
#include <QList>
#include <memory>
class Storage
{
private:
    QList<std::shared_ptr<Shape>> list;
public:
    Storage();
    ~Storage();
    std::shared_ptr<Shape> extract(int i);
    void add(std::shared_ptr<Shape> obj);
    void remove(); //del all list
    int count(); // кол-во
    std::shared_ptr<Shape> get(int indx) const;
    void removeAllSelect();// del selected Shapes
    std::shared_ptr<Shape> topAt(const QPoint& p) const;
    void UnSelect();

};

#endif // STORAGE_H
