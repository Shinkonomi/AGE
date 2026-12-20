#pragma once

#ifdef RHI_EXPORTS
#	define RHI_API __declspec(dllexport)
#else
#	define RHI_API __declspec(dllimport)
#endif

#include <cstdint>

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

namespace AGE {
	namespace RHI {
		RHI_API enum class API_TYPE : uint8_t {
			VULKAN
		};
		RHI_API class API {
		private:
			static VkInstance _vulkanInstance;
			API_TYPE apiType;
		public:
			API(API_TYPE apiType) : apiType(apiType) {}
			RHI_API void init();
			RHI_API void cleanup();
		};
	}
}
