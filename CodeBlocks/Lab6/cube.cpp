#include <GL/glew.h>
#include <iostream>

#include "cube.h"
#include "vertices.h"

Cube::Cube(GLfloat init_velocity_x, GLfloat init_velocity_y){
    velocity_x_ = init_velocity_x;
    velocity_y_ = init_velocity_y;
    animated_ = true;
}


void Cube::Move(GLfloat delta_t){
    if (!animated_) return;
    GLfloat angle_x = delta_t * velocity_x_;
    model_matrix_.RotateAboutX(angle_x);
    GLfloat angle_y = delta_t * velocity_y_;
    model_matrix_.RotateAboutY(angle_y);
}

void Cube::Left(){
    model_matrix_.RotateAboutY(-2);
}

void Cube::Right(){
    model_matrix_.RotateAboutY(2);
}

void Cube::Up(){
    model_matrix_.RotateAboutX(-2);
}

void Cube::Down(){
    model_matrix_.RotateAboutX(2);
}


void Cube::SpeedUpX(){
    velocity_x_ *= 1.09544511501;
}

void Cube::SlowDownX(){
    velocity_x_ /= 1.09544511501;
}

void Cube::SpeedUpY(){
    velocity_y_ *= 1.09544511501;
}

void Cube::SlowDownY(){
    velocity_y_ /= 1.09544511501;
}

void Cube::ToggleAnimated(){
    animated_ = ! animated_;
}

void Cube::Initialize(){
    const ColorVertex kVertices[8] =
    {
        { { -.5f, -.5f,  .5f, 1.0f }, { 1, 1, 1, 1 } },
        { { -.5f,  .5f,  .5f, 1.0f }, { 1, 0, 0, 1 } },
        { {  .5f,  .5f,  .5f, 1.0f }, { 0, 1, 0, 1 } },
        { {  .5f, -.5f,  .5f, 1.0f }, { 1, 1, 0, 1 } },
        { { -.5f, -.5f, -.5f, 1.0f }, { 0, 0, 1, 1 } },
        { { -.5f,  .5f, -.5f, 1.0f }, { 1, 0, 0, 1 } },
        { {  .5f,  .5f, -.5f, 1.0f }, { 1, 0, 1, 1 } },
        { {  .5f, -.5f, -.5f, 1.0f }, { 0, 0, 0, 1 } }
    };

    const GLuint kIndices[36] =
    {
      0,1,2,  0,2,3,
      4,0,3,  4,3,7,
      4,5,1,  4,1,0,
      3,2,6,  3,6,7,
      1,5,6,  1,6,2,
      7,6,5,  7,5,4
    };


    glGenVertexArrays(1, &vao_);
    glBindVertexArray(vao_);

    glGenBuffers(1, &vertex_buffer_);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kVertices), kVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(kVertices[0]), (GLvoid*) 0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(kVertices[0]),
                          (GLvoid*) sizeof(kVertices[0].position));
    glEnableVertexAttribArray(1);


    glGenBuffers(1, &index_buffer_);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, index_buffer_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(kIndices), kIndices, GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

}

void Cube::Draw(const ModelProgram &program) const{

    glUseProgram(program);
    glBindVertexArray(vao_);

    program.SetModelMatrix(model_matrix_);

    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
    glUseProgram(0);


}
