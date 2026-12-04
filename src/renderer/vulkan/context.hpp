#pragma once

#include <include/vulkan.hpp>
#include <renderer/vulkan/validation_layers.hpp>

class VulkanContext {
public:
    void init();

    const vk::raii::Instance& getInstance() const;

private:
    void createInstance();
    std::vector<const char*> getRequiredInstanceExtensions();
    std::vector<const char*> getRequiredGlfwInstanceExtensions();

    vk::raii::Context m_context;
    vk::raii::Instance m_instance = nullptr;
    ValidationLayers m_validationLayers;
};
