#include "app/window.hpp"

#include <iostream>

void Window::init() {
    initGlfw();
    setWindowHints();
    createNativeWindow();
}

void Window::terminate() {
    if (m_nativeWindow != nullptr) {
        glfwDestroyWindow(m_nativeWindow);
        m_nativeWindow = nullptr;
    }
    glfwTerminate();
}

bool Window::shouldRun() {
    return (!glfwWindowShouldClose(m_nativeWindow));
}

void Window::pollEvents() {
    glfwPollEvents();
}

const GLFWwindow* Window::getNativeWindow() const {
    return m_nativeWindow;
}

void Window::initGlfw() {
    if (!glfwInit()) {
        std::cerr << "GLFW failed to initialize!" << std::endl;
    }
}

void Window::setWindowHints() {
    // Tell GLFW to not not create OpenGL context because we are using Vulkan
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    // Disable the ability to resize for now
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
}

WindowDimensions Window::getPrimaryMonitorResolution() {
    GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
    WindowDimensions dimensions = WINDOW_FALLBACK_DIMENSIONS;
    if (primaryMonitor) {
        const GLFWvidmode* mode = glfwGetVideoMode(primaryMonitor);
        dimensions = {mode->width, mode->height};
    }
    return dimensions;
}

void Window::createNativeWindow() {
    m_dimensions = getPrimaryMonitorResolution();
    m_nativeWindow = glfwCreateWindow(m_dimensions.width, m_dimensions.height, WINDOW_TITLE, nullptr, nullptr);
}
