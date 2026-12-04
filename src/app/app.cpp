#include "app/app.hpp"
#include "app/window.hpp"

void App::init() {
    m_window.init();
    m_vulkanContext.init();
}

void App::run() {
    while (m_window.shouldRun()) {
        m_window.pollEvents();
    }
}

void App::terminate() {
    m_window.terminate();
}
