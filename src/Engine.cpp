#include "Engine.hpp"

#include <GL/freeglut.h>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <algorithm>
#include <iostream>

Engine* Engine::active_ = nullptr;

Engine::Engine(EngineConfig config) : config_(config) {
    config_.width = std::max(1, config.width);
    config_.height = std::max(1, config.height);
    setFramesPerSecond(config.framesPerSecond);
}

int Engine::run(int argc, char** argv) {
    if (active_ != nullptr) {
        std::cerr << "Only one Engine can run at a time.\n";
        return 1;
    }

    glutInit(&argc, argv);
    glutInitContextVersion(2, 1);
    glutSetOption(GLUT_ACTION_ON_WINDOW_CLOSE, GLUT_ACTION_GLUTMAINLOOP_RETURNS);

    unsigned int displayMode = GLUT_RGBA;
    displayMode |= config_.doubleBuffer ? GLUT_DOUBLE : GLUT_SINGLE;
    if (config_.depthBuffer) {
        displayMode |= GLUT_DEPTH;
    }
    glutInitDisplayMode(displayMode);
    glutInitWindowSize(config_.width, config_.height);
    if (glutCreateWindow("Silnik 3D Z - Laboratorium 7") < 1) {
        return 1;
    }

    active_ = this;
    running_ = true;
    glClearColor(config_.clearRed, config_.clearGreen, config_.clearBlue, 1.0f);
    if (config_.depthBuffer) {
        glEnable(GL_DEPTH_TEST);
    }

    glutDisplayFunc([] { active_->display(); });
    glutReshapeFunc([](int width, int height) { active_->resize(width, height); });
    glutCloseFunc([] { active_->running_ = false; });

    if (config_.keyboard) {
        glutIgnoreKeyRepeat(1);
        glutKeyboardFunc([](unsigned char key, int, int) { active_->keyPressed(key); });
    }
    if (config_.mouse) {
        glutMouseFunc([](int button, int state, int x, int y) {
            active_->mouseButton(button, state == GLUT_DOWN, x, y);
        });
        glutMotionFunc([](int x, int y) { active_->mouseDragged(x, y); });
    }

    resize(glutGet(GLUT_WINDOW_WIDTH), glutGet(GLUT_WINDOW_HEIGHT));
    if (config_.fullscreen) {
        glutFullScreen();
    }
    previousFrame_ = Clock::now();
    nextFrame_ = previousFrame_;
    scheduleFrame();
    glutMainLoop();

    running_ = false;
    active_ = nullptr;
    return 0;
}

void Engine::stop() {
    if (running_) {
        running_ = false;
        glutLeaveMainLoop();
    }
}

void Engine::setProjection(Projection projection) {
    config_.projection = projection;
    if (running_) {
        glutPostRedisplay();
    }
}

void Engine::setFramesPerSecond(int framesPerSecond) {
    config_.framesPerSecond = std::clamp(framesPerSecond, 1, 240);
    nextFrame_ = Clock::now();
}

void Engine::toggleFullscreen() {
    if (running_) {
        glutFullScreenToggle();
    }
}

void Engine::display() const {
    GLbitfield buffers = GL_COLOR_BUFFER_BIT;
    if (config_.depthBuffer) {
        buffers |= GL_DEPTH_BUFFER_BIT;
    }
    glClear(buffers);

    const float aspect = static_cast<float>(width_) / height_;
    constexpr float nearPlane = 1.0f;
    constexpr float farPlane = 100.0f;
    constexpr float halfHeight = 4.5f;
    const glm::mat4 projectionMatrix = config_.projection == Projection::Perspective
        ? glm::perspective(glm::radians(60.0f), aspect, nearPlane, farPlane)
        : glm::ortho(-halfHeight * aspect, halfHeight * aspect, -halfHeight, halfHeight,
                     nearPlane, farPlane);

    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(projectionMatrix));
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    draw();

    if (config_.doubleBuffer) {
        glutSwapBuffers();
    } else {
        glFlush();
    }
}

void Engine::resize(int width, int height) {
    width_ = std::max(1, width);
    height_ = std::max(1, height);
    glViewport(0, 0, width_, height_);
    glutPostRedisplay();
}

void Engine::tick() {
    if (!running_) {
        return;
    }

    const auto now = Clock::now();
    const std::chrono::duration<float> elapsed = now - previousFrame_;
    previousFrame_ = now;
    update(elapsed.count());
    if (running_) {
        glutPostRedisplay();
        scheduleFrame();
    }
}

void Engine::scheduleFrame() {
    const auto period = std::chrono::duration_cast<Clock::duration>(
        std::chrono::duration<double>(1.0 / config_.framesPerSecond));
    nextFrame_ += period;
    const auto now = Clock::now();
    if (nextFrame_ <= now) {
        nextFrame_ = now + period;
    }

    // Round up so the millisecond timer never requests the frame too early.
    const auto delay = std::chrono::ceil<std::chrono::milliseconds>(nextFrame_ - now);
    glutTimerFunc(static_cast<unsigned int>(delay.count()), [](int) { active_->tick(); }, 0);
}
