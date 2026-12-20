#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <stdint.h>

#include "core.h"

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <Runtime/RHI/src/RHI.h>

using namespace AGE::Core;

AGE::RHI::API RHIApi(AGE::RHI::API_TYPE::VULKAN);

GLFWwindow* window;

void _initWindow(uint16_t width, uint16_t height, const std::string& title) {
	glfwInit();

	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

	window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
}

void _cleanupWindow() {
	glfwDestroyWindow(window);
	glfwTerminate();
}

void AGEApplication::init(uint16_t window_width, uint16_t window_height, const std::string& window_title) {
	_initWindow(window_width, window_height, window_title);
	RHIApi.init();
}
void AGEApplication::gameLoop() {
	while (!glfwWindowShouldClose(window)) {
		glfwPollEvents();
	}
}
void AGEApplication::cleanup() {
	RHIApi.cleanup();
	_cleanupWindow();
}

void AGEApplication::run(uint16_t window_width, uint16_t window_height, const std::string& window_title) {
	AGEApplication::init(window_width, window_height, window_title);
	AGEApplication::gameLoop();
	AGEApplication::cleanup();
}

