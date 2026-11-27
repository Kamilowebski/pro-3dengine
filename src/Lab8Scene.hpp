#pragma once

#include "Geometry.hpp"

class Lab8Scene {
public:
    void draw(float angle) const;

private:
    IndexedCube cube_;
    LetterZ letter_;
};
