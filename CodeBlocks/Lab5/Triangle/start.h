#ifndef START_H
#define START_H

#include <GL/glew.h>

#include "program.h"

// Gwiazda pieciokatna: dwa VAO (obrys i wypelnienie).
class Star{
 public:
    // n = (suma cyfr indeksu) mod 10 -> kolor z tabeli
    void Initialize(int n);
    ~Star();
    void Draw(const Program & program, bool filled);
    static const GLfloat* ColorFor(int n);
    static void BackgroundFor(int n, GLfloat rgb[3]);
 private:
    GLuint vao_[2];
    GLuint vertex_buffer_[2];
    GLuint color_buffer_[2];
    GLsizei count_[2];
    void InitVao(int i, const GLfloat* vertices, const GLfloat* colors, GLsizei count);
};

#endif // START_H
