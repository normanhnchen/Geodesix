#pragma once

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

struct WindowDimensions {
    int width;
    int height;
};

constexpr const char* WINDOW_TITLE = "Geodesix";
constexpr WindowDimensions WINDOW_FALLBACK_DIMENSIONS = {1280, 720};

class Window {
public:
    void init();
    void terminate();

    bool shouldRun();
    void pollEvents();

    const GLFWwindow* getNativeWindow() const;

private:
    void initGlfw();
    void setWindowHints();
    WindowDimensions getPrimaryMonitorResolution();
    void createNativeWindow();

    GLFWwindow* m_nativeWindow = nullptr;

    WindowDimensions m_dimensions = WINDOW_FALLBACK_DIMENSIONS;
};
