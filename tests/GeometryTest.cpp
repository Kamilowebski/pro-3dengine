#include "Lab8Scene.hpp"

#include <array>
#include <cmath>
#include <iostream>
#include <vector>

namespace {
constexpr int width = 576;
constexpr int height = 384;
constexpr float pixelsPerUnit = 64.0f;

using Pixel = std::array<GLubyte, 4>;

bool checkGallery() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    Lab8Scene{}.draw(35.0f);

    std::vector<Pixel> pixels(width * height);
    glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    const auto hasDrawing = [&pixels](float x, float y) {
        const int cx = static_cast<int>(width / 2 + x * pixelsPerUnit);
        const int cy = static_cast<int>(height / 2 + y * pixelsPerUnit);
        int coloredPixels = 0;
        for (int row = cy - 28; row <= cy + 28; ++row) {
            for (int column = cx - 47; column <= cx + 47; ++column) {
                const auto& pixel = pixels[row * width + column];
                coloredPixels += (pixel[0] + pixel[1] + pixel[2] > 40);
            }
        }
        return coloredPixels > 40;
    };

    for (int index = 0; index < 8; ++index) {
        const float x = -3.30f + 2.20f * (index % 4);
        const float y = index < 4 ? 2.25f : 0.75f;
        if (!hasDrawing(x, y)) {
            std::cerr << "Brak prymitywu pod indeksem " << index << '\n';
            return false;
        }
    }
    return hasDrawing(-1.60f, -1.45f) && hasDrawing(1.60f, -1.45f);
}

bool checkCubeFaces() {
    struct View {
        float pitch;
        float yaw;
        std::array<float, 3> color;
    };
    const View views[] = {
        {   0,   0, {0.32f, 0.76f, 0.99f}},
        {   0, 180, {0.96f, 0.46f, 0.51f}},
        {   0, -90, {0.35f, 0.55f, 0.94f}},
        {   0,  90, {0.75f, 0.53f, 0.92f}},
        {  90,   0, {0.52f, 0.92f, 0.78f}},
        { -90,   0, {0.96f, 0.72f, 0.45f}}
    };

    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);
    glCullFace(GL_BACK);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    const GLfloat noAmbient[] = {0, 0, 0, 1};
    const GLfloat towardCamera[] = {0, 0, 1, 0};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, noAmbient);
    glLoadIdentity();
    glLightfv(GL_LIGHT0, GL_POSITION, towardCamera);

    IndexedCube cube;
    for (const auto& view : views) {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glLoadIdentity();
        glRotatef(view.pitch, 1.0f, 0.0f, 0.0f);
        glRotatef(view.yaw, 0.0f, 1.0f, 0.0f);
        cube.draw();

        Pixel pixel{};
        glReadPixels(width / 2, height / 2, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel.data());
        for (std::size_t channel = 0; channel < view.color.size(); ++channel) {
            if (std::abs(pixel[channel] / 255.0f - view.color[channel]) > 0.04f) {
                std::cerr << "Nieprawidlowy kolor sciany przy obrocie "
                          << view.pitch << '/' << view.yaw << '\n';
                return false;
            }
        }
    }
    return true;
}
} // namespace

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitContextVersion(2, 1);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(width, height);
    const int window = glutCreateWindow("Test geometrii laboratorium 8");
    glViewport(0, 0, width, height);
    glClearColor(0, 0, 0, 1);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-4.5, 4.5, -3.0, 3.0, -8.0, 8.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    const bool gallery = checkGallery();
    const bool faces = checkCubeFaces();
    const bool arraysRestored = !glIsEnabled(GL_VERTEX_ARRAY)
        && !glIsEnabled(GL_COLOR_ARRAY) && !glIsEnabled(GL_NORMAL_ARRAY);
    const GLenum error = glGetError();
    glutDestroyWindow(window);
    if (!gallery || !faces || !arraysRestored || error != GL_NO_ERROR) {
        std::cerr << "Galeria: " << gallery << ", sciany: " << faces
                  << ", stan tablic: " << arraysRestored << ", blad OpenGL: " << error << '\n';
        return 1;
    }

    std::cout << "8 trybow, szescian, litera Z i stan OpenGL: OK\n";
}
