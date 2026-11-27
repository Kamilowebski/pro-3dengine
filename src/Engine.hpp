#pragma once

#include <chrono>
#include <string>

enum class Projection { Perspective, Orthographic };

struct EngineConfig {
    int width = 960;
    int height = 640;
    int framesPerSecond = 60;
    bool fullscreen = false;
    bool keyboard = true;
    bool mouse = true;
    bool doubleBuffer = true;
    bool depthBuffer = true;
    Projection projection = Projection::Perspective;
    float clearRed = 0.07f;
    float clearGreen = 0.09f;
    float clearBlue = 0.14f;
    std::string title = "Silnik 3D Z";
};

class Engine {
public:
    explicit Engine(EngineConfig config = {});
    virtual ~Engine() = default;
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    int run(int argc, char** argv);
    void stop();
    void setProjection(Projection projection);
    void setFramesPerSecond(int framesPerSecond);
    void toggleFullscreen();

    Projection projection() const { return config_.projection; }
    int framesPerSecond() const { return config_.framesPerSecond; }

protected:
    virtual void update(float seconds) = 0;
    virtual void draw() const = 0;
    virtual void keyPressed(unsigned char) {}
    virtual void mouseButton(int, bool, int, int) {}
    virtual void mouseDragged(int, int) {}

private:
    using Clock = std::chrono::steady_clock;

    void display() const;
    void resize(int width, int height);
    void tick();
    void scheduleFrame();

    // FreeGLUT uses C callbacks. The pointer connects them to the running engine.
    static Engine* active_;
    EngineConfig config_;
    int width_ = 1;
    int height_ = 1;
    bool running_ = false;
    Clock::time_point previousFrame_;
    Clock::time_point nextFrame_;
};
