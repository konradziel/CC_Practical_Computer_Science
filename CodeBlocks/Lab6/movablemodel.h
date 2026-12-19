#ifndef MOVABLEMODEL_H
#define MOVABLEMODEL_H

#include "matma.h"


class ModelProgram;

class MovableModel{
public:
    virtual void Draw(const ModelProgram & program) const = 0;
    virtual void Move(float delta_t) = 0;
    virtual void SpeedUpX() = 0;
    virtual void SlowDownX() = 0;
    virtual void SpeedUpY() = 0;
    virtual void SlowDownY() = 0;
    virtual void Left() = 0;
    virtual void Right() = 0;
    virtual void Up() = 0;
    virtual void Down() = 0;
    virtual bool IsAnimated() = 0;
protected:
    Mat4 model_matrix_;
};

#endif // MOVABLEMODEL_H
