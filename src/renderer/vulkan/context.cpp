#include "renderer/vulkan/context.hpp"

#include <include/glfw.hpp>

#include <iostream>
#include <stdexcept>
#include <cstring>

void VulkanContext::init() {
    if (ENABLE_VALIDATION_LAYERS) {
        m_validationLayers.init(m_context);
    }

    createInstance();

    if (ENABLE_VALIDATION_LAYERS) {
        m_validationLayers.setupDebugMessenger(m_instance);
    }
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

    auto extensions = getRequiredInstanceExtensions();

    vk::InstanceCreateInfo createInfo{
        .pApplicationInfo = &appInfo,
        .enabledExtensionCount = static_cast<uint32_t>(extensions.size()),
        .ppEnabledExtensionNames = extensions.data()
    };

    if (ENABLE_VALIDATION_LAYERS) {
        m_validationLayers.enable(createInfo);
    }

    m_instance = vk::raii::Instance(m_context, createInfo);
}

std::vector<const char*> VulkanContext::getRequiredInstanceExtensions() {
    auto requiredExtensions = getRequiredGlfwInstanceExtensions();
    if (ENABLE_VALIDATION_LAYERS) {
        auto temp = m_validationLayers.getRequiredInstanceExtensions();
        requiredExtensions.insert(requiredExtensions.end(), temp.begin(), temp.end());
    }
    return requiredExtensions;
}

std::vector<const char*> VulkanContext::getRequiredGlfwInstanceExtensions() {
    /**
     * Get the required Vulkan instance extensions from GLFW.
     */

    uint32_t extensionCount = 0;
    auto extensions = glfwGetRequiredInstanceExtensions(&extensionCount);
    // Check for extension support
    auto extensionProperties = m_context.enumerateInstanceExtensionProperties();
    for (uint32_t i = 0; i < extensionCount; i++) {
        if (std::ranges::none_of(
            extensionProperties,
            [glfwExtension = extensions[i]](const auto& extensionProperty) {
                return strcmp(extensionProperty.extensionName, glfwExtension) == 0;
            }
        )) {
            throw std::runtime_error("Required GLFW extension not supported: " + std::string(extensions[i]));
        }
    }
    return std::vector<const char*>(extensions, extensions + extensionCount);
}
