#pragma once

#ifdef AGE_EXPORTS
#	define AGE_API __declspec(dllexport)
#else
#	define AGE_API __declspec(dllimport)
#endif

#include <iostream>

namespace AGE {
	namespace Core {
		AGE_API class AGEApplication {
		public:
			AGE_API void run(uint16_t window_width, uint16_t window_height, const std::string& window_title);
			AGE_API void init(uint16_t window_width, uint16_t window_height, const std::string& window_title);
			AGE_API void gameLoop();
			AGE_API void cleanup();
		};
	}
}
