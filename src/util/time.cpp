#include "time.h"

#include <GLFW/glfw3.h> // glfwGetTime()

namespace sage {

    Time::timer Time::mainTimer;

    void Time::updateTimer(timer& t) {
        t.priorTime = t.time;
        t.time = static_cast<float>(glfwGetTime()); // currentFrameTime
        t.deltatime = t.time - t.lastFrameTime;
        t.lastFrameTime = t.time;
        t.frame++;
    }

}