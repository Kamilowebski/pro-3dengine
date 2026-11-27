#include "Lab8Scene.hpp"

#include <glm/trigonometric.hpp>

#include <cmath>
#include <iterator>

namespace {
constexpr std::array<float, 3> cyan   = {0.36f, 0.79f, 0.99f};
constexpr std::array<float, 3> mint   = {0.48f, 0.92f, 0.73f};
constexpr std::array<float, 3> amber  = {1.00f, 0.72f, 0.39f};
constexpr std::array<float, 3> coral  = {0.99f, 0.48f, 0.59f};
constexpr std::array<float, 3> violet = {0.77f, 0.59f, 0.99f};

const Primitive3D examples[] = {
    {GL_POINTS, {
        {{-0.57f, -0.32f, 0}, cyan}, {{-0.26f, 0.06f, 0}, mint},
        {{0, -0.14f, 0}, amber}, {{0.23f, 0.32f, 0}, coral}, {{0.56f, 0.08f, 0}, violet}
    }},
    {GL_LINES, {
        {{-0.56f, -0.30f, 0}, cyan}, {{-0.24f, 0.32f, 0}, mint},
        {{0.03f, -0.32f, 0}, amber}, {{0.57f, 0.32f, 0}, coral}
    }},
    {GL_LINE_STRIP, {
        {{-0.61f, -0.30f, 0}, cyan}, {{-0.29f, 0.30f, 0}, mint},
        {{0.04f, -0.13f, 0}, amber}, {{0.44f, 0.28f, 0}, coral}, {{0.62f, 0.04f, 0}, violet}
    }},
    {GL_LINE_LOOP, {
        {{-0.60f, 0, 0}, violet}, {{-0.22f, -0.33f, 0}, cyan},
        {{0.44f, -0.33f, 0}, mint}, {{0.60f, 0.30f, 0}, amber}, {{-0.24f, 0.33f, 0}, coral}
    }},
    {GL_TRIANGLES, {
        {{-0.62f, -0.34f, 0}, cyan}, {{0.00f, -0.34f, 0}, mint}, {{-0.30f, 0.33f, 0}, violet},
        {{0.07f, 0.32f, 0}, coral}, {{0.36f, -0.34f, 0}, amber}, {{0.64f, 0.32f, 0}, violet}
    }},
    {GL_TRIANGLE_STRIP, {
        {{-0.64f, 0.22f, 0}, cyan}, {{-0.58f, -0.31f, 0}, mint},
        {{0.04f, 0.33f, 0}, violet}, {{0.05f, -0.26f, 0}, amber},
        {{0.62f, 0.19f, 0}, coral}, {{0.59f, -0.34f, 0}, violet}
    }},
    {GL_TRIANGLE_FAN, {
        {{0, 0, 0.24f}, amber}, {{0.58f, 0, 0}, cyan}, {{0.28f, 0.34f, 0}, mint},
        {{-0.32f, 0.34f, 0}, violet}, {{-0.60f, 0, 0}, coral},
        {{-0.28f, -0.34f, 0}, amber}, {{0.30f, -0.34f, 0}, violet}, {{0.58f, 0, 0}, cyan}
    }},
    {GL_QUADS, {
        {{-0.55f, -0.31f, 0}, violet}, {{0.36f, -0.31f, 0}, coral},
        {{0.55f, 0.31f, 0}, amber}, {{-0.36f, 0.31f, 0}, cyan}
    }}
};

constexpr const char* labels[] = {
    "Punkty", "Odcinki", "Linia lamana", "Petla",
    "Trojkaty", "Pas trojkatow", "Wachlarz", "Czworokat"
};
static_assert(std::size(examples) == std::size(labels));

void drawLabel(float x, float y, const char* label) {
    auto* font = GLUT_BITMAP_HELVETICA_12;
    const auto* text = reinterpret_cast<const unsigned char*>(label);
    glColor3f(0.82f, 0.86f, 0.94f);
    glRasterPos3f(x, y, 0.0f);
    glBitmap(0, 0, 0.0f, 0.0f, -glutBitmapLength(font, text) / 2.0f, 0.0f, nullptr);
    glutBitmapString(font, text);
}
} // namespace

void Lab8Scene::draw(float angle) const {
    glPushAttrib(GL_POINT_BIT | GL_LINE_BIT);
    glPointSize(8.0f);
    glLineWidth(2.0f);
    for (std::size_t index = 0; index < std::size(examples); ++index) {
        const float x = -3.30f + 2.20f * (index % 4);
        const float y = index < 4 ? 2.25f : 0.75f;
        glPushMatrix();
        glTranslatef(x, y, 0.0f);
        examples[index].draw();
        glPopMatrix();
        drawLabel(x, y - 0.58f, labels[index]);
    }
    glPopAttrib();

    glPushMatrix();
    glTranslatef(-1.60f, -1.45f, 0.0f);
    glRotatef(20.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(angle, 0.0f, 1.0f, 0.0f);
    cube_.draw();
    glPopMatrix();
    drawLabel(-1.60f, -2.53f, "Szescian indeksowany");

    glPushMatrix();
    glTranslatef(1.60f, -1.45f, 0.0f);
    glRotatef(9.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(35.0f * std::sin(glm::radians(angle)), 0.0f, 1.0f, 0.0f);
    letter_.draw();
    glPopMatrix();
    drawLabel(1.60f, -2.53f, "Litera Z");
}
