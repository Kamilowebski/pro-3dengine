#include "Geometry.hpp"

#include <iterator>

namespace {
void useVertices(const Vertex3D& first) {
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_COLOR_ARRAY);
    glVertexPointer(3, GL_FLOAT, sizeof(Vertex3D), first.position.data());
    glColorPointer(3, GL_FLOAT, sizeof(Vertex3D), first.color.data());
}
} // namespace

Primitive3D::Primitive3D(GLenum mode, std::initializer_list<Vertex3D> vertices)
    : mode_(mode), vertices_(vertices) {}

void Primitive3D::draw() const {
    if (vertices_.empty()) {
        return;
    }

    glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
    useVertices(vertices_.front());
    glDisableClientState(GL_NORMAL_ARRAY);
    glDrawArrays(mode_, 0, static_cast<GLsizei>(vertices_.size()));
    glPopClientAttrib();
}

IndexedCube::IndexedCube() {
    constexpr std::array<float, 3> corners[] = {
        {-0.5f, -0.5f, -0.5f}, { 0.5f, -0.5f, -0.5f},
        { 0.5f,  0.5f, -0.5f}, {-0.5f,  0.5f, -0.5f},
        {-0.5f, -0.5f,  0.5f}, { 0.5f, -0.5f,  0.5f},
        { 0.5f,  0.5f,  0.5f}, {-0.5f,  0.5f,  0.5f}
    };
    struct Face {
        std::array<std::size_t, 4> corners;
        std::array<float, 3> normal;
        std::array<float, 3> color;
    };
    // Kolejność narożników na każdej ścianie jest CCW, patrząc od zewnątrz.
    constexpr Face faces[] = {
        {{4, 5, 6, 7}, { 0,  0,  1}, {0.32f, 0.76f, 0.99f}},
        {{1, 0, 3, 2}, { 0,  0, -1}, {0.96f, 0.46f, 0.51f}},
        {{5, 1, 2, 6}, { 1,  0,  0}, {0.35f, 0.55f, 0.94f}},
        {{0, 4, 7, 3}, {-1,  0,  0}, {0.75f, 0.53f, 0.92f}},
        {{7, 6, 2, 3}, { 0,  1,  0}, {0.52f, 0.92f, 0.78f}},
        {{0, 1, 5, 4}, { 0, -1,  0}, {0.96f, 0.72f, 0.45f}}
    };
    constexpr GLushort triangleIndices[] = {0, 1, 2, 0, 2, 3};
    for (std::size_t face = 0; face < std::size(faces); ++face) {
        const auto& data = faces[face];
        const auto first = static_cast<GLushort>(4 * face);
        for (std::size_t corner = 0; corner < data.corners.size(); ++corner) {
            vertices_[first + corner] = {corners[data.corners[corner]], data.color};
            normals_[first + corner] = data.normal;
        }
        for (std::size_t index = 0; index < std::size(triangleIndices); ++index) {
            indices_[6 * face + index] = first + triangleIndices[index];
        }
    }
}

void IndexedCube::draw() const {
    glPushClientAttrib(GL_CLIENT_VERTEX_ARRAY_BIT);
    useVertices(vertices_.front());
    glEnableClientState(GL_NORMAL_ARRAY);
    glNormalPointer(GL_FLOAT, sizeof(normals_[0]), normals_.front().data());
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indices_.size()),
                   GL_UNSIGNED_SHORT, indices_.data());
    glPopClientAttrib();
}

namespace {
void drawBar(const IndexedCube& cube, float y, float angle, float length) {
    glPushMatrix();
    glTranslatef(0.0f, y, 0.0f);
    glRotatef(angle, 0.0f, 0.0f, 1.0f);
    glScalef(length, 0.26f, 0.30f);
    cube.draw();
    glPopMatrix();
}
} // namespace

void LetterZ::draw() const {
    drawBar(cube_,  0.60f,  0.0f, 1.65f);
    drawBar(cube_,  0.00f, 45.0f, 1.78f);
    drawBar(cube_, -0.60f,  0.0f, 1.65f);
}
