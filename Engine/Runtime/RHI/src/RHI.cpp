#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <vector>
#include <string>
#include <string_view>
#include <format>
#include <algorithm>

#include "RHI.h"

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

using namespace AGE::RHI;

void _vkCreateInstance(VkInstance& instance) {
	VkApplicationInfo vulkanAppInfo{};
	vulkanAppInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	vulkanAppInfo.pApplicationName = "AGE Game";
	vulkanAppInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	vulkanAppInfo.pEngineName = "AGE";
	vulkanAppInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
	vulkanAppInfo.apiVersion = VK_API_VERSION_1_4;

	VkInstanceCreateInfo createInfo{};
	createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	createInfo.pApplicationInfo = &vulkanAppInfo;

	uint32_t glfwExtensionCount = 0;
	const char** glfwExtensions;

	glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

	std::vector<const char*> requiredExtensions;

	for (uint32_t i = 0; i < glfwExtensionCount; i++) {
		requiredExtensions.emplace_back(glfwExtensions[i]);
	}

	requiredExtensions.emplace_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);

	createInfo.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;

	uint32_t extensionCount = 0;
	vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);
	std::vector<VkExtensionProperties> extensions(extensionCount);
	vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensions.data());

	for (const auto& requiredExtension : requiredExtensions) {
		auto it = std::find_if(extensions.begin(), extensions.end(), [&requiredExtension](const VkExtensionProperties& extension) {
			return std::string_view(extension.extensionName) == std::string_view(requiredExtension);
		});

		if (it == extensions.end()) {
			throw std::runtime_error(std::format("Your driver doesn't support the following extension: {}", requiredExtension));
		}
	}

	createInfo.enabledExtensionCount = static_cast<uint32_t>(requiredExtensions.size());
	createInfo.ppEnabledExtensionNames = requiredExtensions.data();



	createInfo.enabledLayerCount = 0;

	if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS) {
		throw std::runtime_error("Failed to create vulkan instance!");
	}
}

void API::init() {
	switch (API::apiType) {
		case API_TYPE::VULKAN:
			_vkCreateInstance(API::_vulkanInstance);
			break;
	}
}
void API::cleanup() {
	switch (API::apiType) {
	case API_TYPE::VULKAN:
		vkDestroyInstance(API::_vulkanInstance, nullptr);
	}
}