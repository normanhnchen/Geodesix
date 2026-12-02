#include "app/app.hpp"
#include "app/window.hpp"

void App::init() {
    m_window.init();
}

void App::run() {

}

void App::destroy() {
    m_window.destroy();
}
