#pragma once

#include <GL/freeglut.h>

#include <array>
#include <initializer_list>
#include <vector>

struct Vertex3D {
    std::array<float, 3> position;
    std::array<float, 3> color;
};

class Primitive3D {
public:
    Primitive3D(GLenum mode, std::initializer_list<Vertex3D> vertices);
    void draw() const;

private:
    GLenum mode_;
    std::vector<Vertex3D> vertices_;
};

class IndexedCube {
public:
    IndexedCube();
    void draw() const;

private:
    std::array<Vertex3D, 24> vertices_{};
    std::array<std::array<float, 3>, 24> normals_{};
    std::array<GLushort, 36> indices_{};
};

class LetterZ {
public:
    void draw() const;

private:
    IndexedCube cube_;
};
