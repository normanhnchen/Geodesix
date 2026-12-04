#pragma once

#include <include/vulkan.hpp>

#include <iostream>
#include <vector>

constexpr bool ENABLE_VALIDATION_LAYERS = true;

class ValidationLayers {
public:
    void init(const vk::raii::Context& context);
    std::vector<const char*> getRequiredInstanceExtensions();
    void enable(vk::InstanceCreateInfo& createInfo);
    void setupDebugMessenger(const vk::raii::Instance& instance);

private:
    static VKAPI_ATTR vk::Bool32 VKAPI_CALL debugCallback(
        vk::DebugUtilsMessageSeverityFlagBitsEXT severity,
        vk::DebugUtilsMessageTypeFlagsEXT type,
        const vk::DebugUtilsMessengerCallbackDataEXT* pCallbackData,
        void* pUserData
    ) {
        std::cerr
            << "[VULKAN VALIDATION]"
            << "\nSeverity: " << to_string(severity)
            << "\nType: " << to_string(type)
            << "\nMessage: " << pCallbackData->pMessage
            << "\n\n";
        return vk::False;
    }

    const std::vector<const char*> m_validationLayers = {
        "VK_LAYER_KHRONOS_validation"
    };

    vk::raii::DebugUtilsMessengerEXT m_debugMessenger = nullptr;
};
