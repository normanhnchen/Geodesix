#pragma once

#include "app/window.hpp"
#include "renderer/vulkan/context.hpp"

class App {
public:
    void init();
    void run();
    void terminate();

private:
    Window m_window;
    VulkanContext m_vulkanContext;
};
