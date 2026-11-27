#include "Engine.hpp"
#include "Lab8Scene.hpp"

#include <GL/freeglut.h>

#include <algorithm>
#include <cmath>
#include <string>

class Demo final : public Engine {
public:
    Demo() : Engine(demoConfig()) {}

private:
    static EngineConfig demoConfig() {
        EngineConfig config;
        config.title = "Silnik 3D Z - Lab 8 - perspektywa - limit 60 FPS";
        return config;
    }

    void update(float seconds) override {
        angle_ = std::fmod(angle_ + 35.0f * seconds, 360.0f);
    }

    void draw() const override {
        glTranslatef(0.0f, 0.0f, -9.0f);
        glRotatef(pitch_, 1.0f, 0.0f, 0.0f);
        glRotatef(yaw_, 0.0f, 1.0f, 0.0f);

        scene_.draw(angle_);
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
        const auto title = std::string("Silnik 3D Z - Lab 8 - ") + mode + " - limit "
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

    Lab8Scene scene_;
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
