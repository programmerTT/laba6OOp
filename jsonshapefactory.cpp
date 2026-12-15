#include "jsonshapefactory.h"

#include "eleps.h"
#include "square.h"
#include "triangle.h"
#include "group.h"

std::shared_ptr<Shape> JsonShapeFactory::createShape(const QJsonObject& obj) const {
    QString type = obj["type"].toString();
    qDebug()<<type;
    std::shared_ptr<Shape> shape;

    if (type == "eleps")
        shape = std::make_shared<eleps>();

    else if (type == "square")
        shape = std::make_shared<square>();

    else if (type == "triangle")
        shape = std::make_shared<triangle>();

    else if (type == "group")
        shape = std::make_shared<group>();

    if (!shape)
        return nullptr;

    shape->load(obj, *this);

    return shape;
}