#include "renderer/vulkan/validation_layers.hpp"

#include <algorithm>
#include <ranges>
#include <stdexcept>
#include <string>
#include <cstring>

void ValidationLayers::init(const vk::raii::Context& context) {
    /**
     * Gets the required Vulkan validation layer extensions and checks if they are supported.
     */

    std::vector<char const*> requiredLayers;
    requiredLayers.assign(m_validationLayers.begin(), m_validationLayers.end());

    // Check if the required layers are supported by Vulkan
    auto layerProperties = context.enumerateInstanceLayerProperties();
    auto unsupportedLayerIt = std::ranges::find_if(
        requiredLayers,
        [&layerProperties](auto const &requiredLayer) {
	        return std::ranges::none_of(layerProperties,
                [requiredLayer](auto const &layerProperty) {
                    return strcmp(layerProperty.layerName, requiredLayer) == 0;
                }
            );
        }
    );
    if (unsupportedLayerIt != requiredLayers.end()) {
        throw std::runtime_error("Required layer not supported: " + std::string(*unsupportedLayerIt));
    }
}

std::vector<const char*> ValidationLayers::getRequiredInstanceExtensions() {
    /**
     * Get the required Vulkan instance extensions from the validation layers.
     */

    return {
        vk::EXTDebugUtilsExtensionName
    };
}

void ValidationLayers::enable(vk::InstanceCreateInfo& createInfo) {
    createInfo.enabledLayerCount = static_cast<uint32_t>(m_validationLayers.size());
    createInfo.ppEnabledLayerNames = m_validationLayers.data();
}

void ValidationLayers::setupDebugMessenger(const vk::raii::Instance& instance) {
    vk::DebugUtilsMessageSeverityFlagsEXT severityFlags(
        vk::DebugUtilsMessageSeverityFlagBitsEXT::eWarning |
        vk::DebugUtilsMessageSeverityFlagBitsEXT::eError
    );
    vk::DebugUtilsMessageTypeFlagsEXT messageTypeFlags(
        vk::DebugUtilsMessageTypeFlagBitsEXT::eGeneral |
        vk::DebugUtilsMessageTypeFlagBitsEXT::ePerformance |
        vk::DebugUtilsMessageTypeFlagBitsEXT::eValidation
    );
    vk::DebugUtilsMessengerCreateInfoEXT debugUtilsMessengerCreateInfoEXT{
        .messageSeverity = severityFlags,
        .messageType = messageTypeFlags,
        .pfnUserCallback = &debugCallback};
    
    m_debugMessenger = instance.createDebugUtilsMessengerEXT( debugUtilsMessengerCreateInfoEXT );
}
