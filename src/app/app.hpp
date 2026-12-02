#pragma once

#include "app/window.hpp"

class App {
public:
    void init();
    void run();
    void terminate();

private:
    Window m_window;
};
