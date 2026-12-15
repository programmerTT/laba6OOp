#ifndef JSONSHAPEFACTORY_H
#define JSONSHAPEFACTORY_H
#include "ShapeFactory.h"

class JsonShapeFactory : public ShapeFactory {
public:
    std::shared_ptr<Shape> createShape(
        const QJsonObject& obj
        ) const override;
};

#endif // JSONSHAPEFACTORY_H
