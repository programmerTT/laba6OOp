#ifndef SIZECOMAND_H
#define SIZECOMAND_H
#include "Icomand.h"
#include "storage.h"
#include <vector>
class sizecomand: public Icomand
{
private:
    int dxsize, dysize ;
    std::vector<std::shared_ptr<Shape>> vec;
public:
    sizecomand(int INPdxsize, int INPdysize): dxsize(INPdxsize),dysize(INPdysize){};
    void execute(Storage storage,QSize AreaSize)override;
    void unexecute()override;
    ~sizecomand()=default;
};

#endif // SIZECOMAND_H
