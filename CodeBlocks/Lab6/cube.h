#ifndef CUBE_H
#define CUBE_H

#include <GL/glew.h>

#include "indexmodel.h"
#include "movablemodel.h"
#include "modelprogram.h"
#include "matma.h"

class Cube: public IndexModel, public MovableModel{
 public:
    Cube(GLfloat init_velocity_x=45, GLfloat init_velocity_y=45);
    void Initialize();
    void Draw(const ModelProgram & program) const;
    void Move(GLfloat delta_t);
    void SpeedUpX();
    void SlowDownX();
    void SpeedUpY();
    void SlowDownY();
    void Left();
    void Right();
    void Up();
    void Down();
    void ToggleAnimated();
    bool IsAnimated(){return animated_;}
 private:
    GLfloat velocity_x_;
    GLfloat velocity_y_;
    bool animated_;
};

#endif // CUBE_H
