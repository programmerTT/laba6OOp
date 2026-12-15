#ifndef SHAPEFACTORY_H
#define SHAPEFACTORY_H
#include <QJsonObject>

class Shape;

class ShapeFactory {
public:
    virtual ~ShapeFactory() = default;

    virtual std::shared_ptr<Shape> createShape(
        const QJsonObject& obj
        ) const = 0;
};



#endif // SHAPEFACTORY_H
