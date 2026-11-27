#include "Engine.hpp"
#include "Primitives.hpp"

#include <GL/freeglut.h>

#include <algorithm>
#include <cmath>
#include <string>

class Demo final : public Engine {
private:
    void update(float seconds) override {
        angle_ = std::fmod(angle_ + 35.0f * seconds, 360.0f);
    }

    void draw() const override {
        glTranslatef(0.0f, 0.0f, -9.0f);
        glRotatef(pitch_, 1.0f, 0.0f, 0.0f);
        glRotatef(yaw_, 0.0f, 1.0f, 0.0f);

        // These two cubes have the same size but sit at different depths.
        drawCube(-2.35f, 0.65f, 2.0f);
        drawCube(2.35f, 0.65f, -2.0f);

        glPushMatrix();
        glTranslatef(-0.85f, -1.65f, 0.0f);
        glRotatef(angle_, 0.0f, 1.0f, 0.0f);
        glColor3f(0.38f, 0.86f, 1.0f);
        Primitives::sphere(0.7, true);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(1.25f, -1.65f, 0.0f);
        glRotatef(angle_, 0.0f, 1.0f, 0.0f);
        glColor3f(1.0f, 0.49f, 0.57f);
        Primitives::teapot(0.8, true);
        glPopMatrix();
    }

    void drawCube(float x, float y, float z) const {
        glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(angle_, 0.0f, 1.0f, 0.0f);
        glColor3f(1.0f, 0.76f, 0.35f);
        Primitives::cube(1.5, true);
        glPopMatrix();
    }

    void keyPressed(unsigned char key) override {
        switch (key) {
        case 27: stop(); return;
        case 'p': case 'P': setProjection(Projection::Perspective); break;
        case 'o': case 'O': setProjection(Projection::Orthographic); break;
        case '1': setFramesPerSecond(30); break;
        case '2': setFramesPerSecond(60); break;
        case '3': setFramesPerSecond(120); break;
        case 'f': case 'F': toggleFullscreen(); break;
        case 'r': case 'R': pitch_ = yaw_ = 0.0f; break;
        default: return;
        }

        const auto mode = projection() == Projection::Perspective
            ? "perspektywa" : "ortogonalne";
        const auto title = std::string("Silnik 3D Z - ") + mode + " - limit "
            + std::to_string(framesPerSecond()) + " FPS";
        glutSetWindowTitle(title.c_str());
    }

    void mouseButton(int button, bool pressed, int x, int y) override {
        if (button == GLUT_LEFT_BUTTON) {
            dragging_ = pressed;
            mouseX_ = x;
            mouseY_ = y;
        }
    }

    void mouseDragged(int x, int y) override {
        if (!dragging_) {
            return;
        }
        yaw_ = std::fmod(yaw_ + (x - mouseX_) * 0.4f, 360.0f);
        pitch_ = std::clamp(pitch_ + (y - mouseY_) * 0.4f, -80.0f, 80.0f);
        mouseX_ = x;
        mouseY_ = y;
    }

    float angle_ = 25.0f;
    float pitch_ = 0.0f;
    float yaw_ = 0.0f;
    int mouseX_ = 0;
    int mouseY_ = 0;
    bool dragging_ = false;
};

int main(int argc, char** argv) {
    Demo demo;
    return demo.run(argc, argv);
}
