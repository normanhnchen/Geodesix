#pragma once

#include "app/window.hpp"

class App {
public:
    void init();
    void run();
    void destroy();

    Window m_window;

private:
};
