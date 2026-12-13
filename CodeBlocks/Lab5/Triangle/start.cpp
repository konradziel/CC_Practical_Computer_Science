#include "start.h"

#include <cmath>
#include <vector>

namespace {
const GLfloat kColorTable[10][4] = {
    {1.0f, 0.0f, 0.0f, 1.0f},   // 0 czerwony
    {0.0f, 1.0f, 0.0f, 1.0f},   // 1 zielony
    {0.0f, 0.0f, 1.0f, 1.0f},   // 2 niebieski
    {1.0f, 1.0f, 0.0f, 1.0f},   // 3 zolty
    {0.0f, 0.0f, 0.0f, 1.0f},   // 4 czarny
    {1.0f, 0.0f, 1.0f, 1.0f},   // 5 fuchsia
    {0.0f, 1.0f, 1.0f, 1.0f},   // 6 cyan
    {0.6f, 0.3f, 0.1f, 1.0f},   // 7 brazowy
    {0.5f, 0.5f, 0.0f, 1.0f},   // 8 oliwkowy
    {1.0f, 0.5f, 0.0f, 1.0f}    // 9 pomaranczowy
};
const int kPoints = 5;
const float kOuter = 0.8f;
const float kInner = 0.35f;
const float kPi = 3.14159265358979f;
}

const GLfloat* Star::ColorFor(int n){
    return kColorTable[n];
}

void Star::BackgroundFor(int n, GLfloat rgb[3]){
    // czarna gwiazda byla by niewidoczna na czarnym tle
    GLfloat v = (n == 4) ? 1.0f : 0.0f;
    rgb[0] = rgb[1] = rgb[2] = v;
}

void Star::InitVao(int i, const GLfloat* vertices, const GLfloat* colors, GLsizei count){
    count_[i] = count;
    glGenVertexArrays(1, &vao_[i]);
    glBindVertexArray(vao_[i]);

    glGenBuffers(1, &vertex_buffer_[i]);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_[i]);
    glBufferData(GL_ARRAY_BUFFER, count * 4 * sizeof(GLfloat), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &color_buffer_[i]);
    glBindBuffer(GL_ARRAY_BUFFER, color_buffer_[i]);
    glBufferData(GL_ARRAY_BUFFER, count * 4 * sizeof(GLfloat), colors, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Star::Initialize(int n){
    const int kRim = 2 * kPoints;

    // obwod: na przemian czubek i wglebienie, od gornego czubka
    std::vector<GLfloat> rim;
    for (int k = 0; k < kRim; ++k){
        float r = (k % 2 == 0) ? kOuter : kInner;
        float a = kPi / 2.0f + k * kPi / kPoints;
        rim.push_back(r * std::cos(a));
        rim.push_back(r * std::sin(a));
        rim.push_back(0.0f);
        rim.push_back(1.0f);
    }

    // VAO 0: obrys (GL_LINE_LOOP)
    std::vector<GLfloat> colors0;
    for (int k = 0; k < kRim; ++k)
        colors0.insert(colors0.end(), kColorTable[n], kColorTable[n] + 4);
    InitVao(0, rim.data(), colors0.data(), kRim);

    // VAO 1: wypelnienie (GL_TRIANGLE_FAN): srodek, obwod, powtorzony pierwszy punkt
    std::vector<GLfloat> fan = {0.0f, 0.0f, 0.0f, 1.0f};
    fan.insert(fan.end(), rim.begin(), rim.end());
    fan.insert(fan.end(), rim.begin(), rim.begin() + 4);
    std::vector<GLfloat> colors1;
    for (int k = 0; k < kRim + 2; ++k)
        colors1.insert(colors1.end(), kColorTable[n], kColorTable[n] + 4);
    InitVao(1, fan.data(), colors1.data(), kRim + 2);
}

Star::~Star(){
    glBindVertexArray(0);
    for (int i = 0; i < 2; ++i){
        glDeleteBuffers(1, &color_buffer_[i]);
        glDeleteBuffers(1, &vertex_buffer_[i]);
        glDeleteVertexArrays(1, &vao_[i]);
    }
}

void Star::Draw(const Program &program, bool filled){
    int i = filled ? 1 : 0;
    glUseProgram(program);
    glBindVertexArray(vao_[i]);
    glDrawArrays(filled ? GL_TRIANGLE_FAN : GL_LINE_LOOP, 0, count_[i]);
    glBindVertexArray(0);
    glUseProgram(0);
}
