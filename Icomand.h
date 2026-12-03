#ifndef ALLCOMANDS_H
#define ALLCOMANDS_H
#include <QSize>
#include <QDebug>
#include "storage.h"
class Icomand
{
public:
    virtual void execute(Storage storag, QSize AreaSize) = 0;
    virtual void unexecute() =0;

    virtual ~Icomand(){}
};

#endif // ALLCOMANDS_H
