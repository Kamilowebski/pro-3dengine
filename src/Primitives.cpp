#include "Primitives.hpp"

#include <GL/freeglut.h>

void Primitives::cube(double size, bool wireframe) {
    if (wireframe) {
        glutWireCube(size);
    } else {
        glutSolidCube(size);
    }
}

void Primitives::sphere(double radius, bool wireframe) {
    constexpr int slices = 24;
    constexpr int stacks = 16;
    if (wireframe) {
        glutWireSphere(radius, slices, stacks);
    } else {
        glutSolidSphere(radius, slices, stacks);
    }
}

void Primitives::teapot(double size, bool wireframe) {
    if (wireframe) {
        glutWireTeapot(size);
    } else {
        glutSolidTeapot(size);
    }
}
