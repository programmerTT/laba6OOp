#ifndef FACTORY_H
#define FACTORY_H

#pragma once

#include "Shape.h"
#include "eleps.h"
#include "triangle.h"
#include "Square.h"
#include <QDebug>
#include <memory>

enum class ShapeType {
    Circle,
    Square,
    Triangle
};

class factory {
public:
    static std::shared_ptr<Shape> createShape(ShapeType type, int x, int y) {
        switch (type) {
        case ShapeType::Circle:
            return std::make_shared<eleps>(x,y);

        case ShapeType::Square:
            return std::make_shared<square>(x,y);
        case ShapeType::Triangle:
            return std::make_shared<triangle>(x,y);
        }

        return nullptr;
    }
};

#endif // FACTORY_H
