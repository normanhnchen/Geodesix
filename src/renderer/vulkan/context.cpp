#include "renderer/vulkan/context.hpp"

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <iostream>
#include <stdexcept>
#include <cstring>

void VulkanContext::init() {
    createInstance();
}

const vk::raii::Instance& VulkanContext::getInstance() const {
    return m_instance;
}

void VulkanContext::createInstance() {
    constexpr vk::ApplicationInfo appInfo{
        .pApplicationName = "Geodesix",
        .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
        .pEngineName = "No Engine",
        .engineVersion = VK_MAKE_VERSION(1, 0, 0),
        .apiVersion = vk::ApiVersion14
    };
    uint32_t glfwExtensionCount;
    auto glfwExtensions = getGlfwExtensions(glfwExtensionCount);
    vk::InstanceCreateInfo createInfo{
        .pApplicationInfo = &appInfo,
        .enabledExtensionCount = glfwExtensionCount,
        .ppEnabledExtensionNames = glfwExtensions
    };
    m_instance = vk::raii::Instance(m_context, createInfo);
}

const char** VulkanContext::getGlfwExtensions(uint32_t& extensionCount) {
    /**
     * Get the required Vulkan instance extensions from GLFW.
     */

    extensionCount = 0;
    auto extensions = glfwGetRequiredInstanceExtensions(&extensionCount);
    // Check for extension support
    auto extensionProperties = m_context.enumerateInstanceExtensionProperties();
    for (auto i = 0; i < extensionCount; i++) {
        if (std::ranges::none_of(
            extensionProperties,
            [glfwExtension = extensions[i]](const auto& extensionProperty) {
                return strcmp(extensionProperty.extensionName, glfwExtension) == 0;
            }
        )) {
            throw std::runtime_error("Required GLFW extension not supported: " + std::string(extensions[i]));
        }
    }
    return extensions;
}
