#ifndef MOVECOMMAND_H
#define MOVECOMMAND_H
#include "Icomand.h"
#include <vector>
#include <QDebug>
#include "Shape.h"
#include "storage.h"
#include <map>
class moveCommand: public Icomand
{
private:
    int dx,dy;
    std::map<std::shared_ptr<Shape>,QPoint>prevPos;
    std::vector<std::shared_ptr<Shape>> vec;
public:
    moveCommand(int _dx, int _dy): dx(_dx), dy(_dy){};

    void execute(Storage storage,QSize AreaSize) override;
    void unexecute() override;
    ~moveCommand()override {};
};

#endif // MOVECOMMAND_H
