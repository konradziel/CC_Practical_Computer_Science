#include "circle.h"

#include <cmath>
#include <vector>

#include "start.h"

void Circle::Initialize(int n){
    const int kSegments = 100;
    const float kRadius = 0.8f;
    const float kPi = 3.14159265358979f;

    std::vector<GLfloat> vertices, colors;
    const GLfloat* c = Star::ColorFor(n);
    for (int k = 0; k < kSegments; ++k){
        float a = 2.0f * kPi * k / kSegments;
        vertices.push_back(kRadius * std::cos(a));
        vertices.push_back(kRadius * std::sin(a));
        vertices.push_back(0.0f);
        vertices.push_back(1.0f);
        colors.insert(colors.end(), c, c + 4);
    }
    count_ = kSegments;

    glGenVertexArrays(1, &vao_);
    glBindVertexArray(vao_);

    glGenBuffers(1, &vertex_buffer_);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GLfloat), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &color_buffer_);
    glBindBuffer(GL_ARRAY_BUFFER, color_buffer_);
    glBufferData(GL_ARRAY_BUFFER, colors.size() * sizeof(GLfloat), colors.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

Circle::~Circle(){
    glBindVertexArray(0);
    glDeleteBuffers(1, &color_buffer_);
    glDeleteBuffers(1, &vertex_buffer_);
    glDeleteVertexArrays(1, &vao_);
}

void Circle::Draw(const Program &program){
    glUseProgram(program);
    glBindVertexArray(vao_);
    glDrawArrays(GL_LINE_LOOP, 0, count_);
    glBindVertexArray(0);
    glUseProgram(0);
}
