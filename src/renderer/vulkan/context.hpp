#pragma once

#define VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
#if defined(__INTELLISENSE__) || !defined(USE_CPP20_MODULES)
#include <vulkan/vulkan_raii.hpp>
#else
import vulkan_hpp;
#endif

class VulkanContext {
public:
    void init();

    const vk::raii::Instance& getInstance() const;

private:
    void createInstance();
    const char** getGlfwExtensions(uint32_t& extensionCount);

    vk::raii::Context m_context;
    vk::raii::Instance m_instance = nullptr;
};
