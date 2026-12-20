#include "RHI.h"

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

using namespace AGE::RHI;

void API::init(API_TYPE api_type) {
	switch (api_type) {
		case API_TYPE::VULKAN:
			break;
	}
}
void API::cleanup() {

}