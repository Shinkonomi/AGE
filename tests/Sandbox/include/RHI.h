#pragma once

#ifdef RHI_EXPORTS
#	define RHI_API __declspec(dllexport)
#else
#	define RHI_API __declspec(dllimport)
#endif

#include <cstdint>

#include <GLFW/glfw3.h>

namespace AGE {
	namespace RHI {
		RHI_API enum class API_TYPE : uint8_t {
			VULKAN
		};
		RHI_API class API {
		public:
			RHI_API void init(API_TYPE type);
			RHI_API void cleanup();
		};
	}
}
