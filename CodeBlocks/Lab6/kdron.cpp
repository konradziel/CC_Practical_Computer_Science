#include <GL/glew.h>

#include "kdron.h"
#include "vertices.h"

static const GLsizei kIndexCount = 60;

KDron::KDron(GLfloat init_velocity_x, GLfloat init_velocity_y){
    velocity_x_ = init_velocity_x;
    velocity_y_ = init_velocity_y;
    animated_ = true;
}


void KDron::Move(GLfloat delta_t){
    if (!animated_) return;
    GLfloat angle_x = delta_t * velocity_x_;
    model_matrix_.RotateAboutX(angle_x);
    GLfloat angle_y = delta_t * velocity_y_;
    model_matrix_.RotateAboutY(angle_y);
}

void KDron::Left(){
    model_matrix_.RotateAboutY(-2);
}

void KDron::Right(){
    model_matrix_.RotateAboutY(2);
}

void KDron::Up(){
    model_matrix_.RotateAboutX(-2);
}

void KDron::Down(){
    model_matrix_.RotateAboutX(2);
}


void KDron::SpeedUpX(){
    velocity_x_ *= 1.09544511501;
}

void KDron::SlowDownX(){
    velocity_x_ /= 1.09544511501;
}

void KDron::SpeedUpY(){
    velocity_y_ *= 1.09544511501;
}

void KDron::SlowDownY(){
    velocity_y_ /= 1.09544511501;
}

void KDron::ToggleAnimated(){
    animated_ = ! animated_;
}

void KDron::Initialize(){
    const ColorVertex kVertices[12] =
    {
        { { -.5f, -.5f,  .5f, 1.0f }, { 0, 0, 1, 1 } },
        { {  .5f, -.5f,  .5f, 1.0f }, { 1, 0, 1, 1 } },
        { {  .5f, -.5f, -.5f, 1.0f }, { 0, 1, 1, 1 } },
        { { -.5f, -.5f, -.5f, 1.0f }, { .3f, .3f, .3f, 1 } },
        { { -.5f,  .0f,  .5f, 1.0f }, { 0, 1, 0, 1 } },
        { {  .5f,  .0f,  .5f, 1.0f }, { 0, 0, 1, 1 } },
        { {  .5f,  .0f, -.5f, 1.0f }, { 1, 0, 1, 1 } },
        { { -.5f,  .0f, -.5f, 1.0f }, { 0, 1, 1, 1 } },
        { {  .0f, -.5f,  .5f, 1.0f }, { 1, 0, 0, 1 } },
        { {  .5f,  .0f,  .0f, 1.0f }, { 1, .5f, 0, 1 } },
        { {  .0f,  .5f, -.5f, 1.0f }, { 1, 1, 1, 1 } },
        { { -.5f,  .0f,  .0f, 1.0f }, { 1, 1, 0, 1 } }
    };

    const GLuint kIndices[kIndexCount] =
    {
      8,9,10,   8,10,11,
      8,5,9,
      9,6,10,
      10,7,11,
      11,4,8,
      8,0,3,    8,3,2,    8,2,1,
      0,8,4,
      8,1,5,
      9,5,1,    9,1,2,    9,2,6,
      10,6,2,   10,2,3,   10,3,7,
      11,7,3,   11,3,0,   11,0,4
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

void KDron::Draw(const ModelProgram &program) const{

    glUseProgram(program);
    glBindVertexArray(vao_);

    program.SetModelMatrix(model_matrix_);

    glDrawElements(GL_TRIANGLES, kIndexCount, GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
    glUseProgram(0);


}
