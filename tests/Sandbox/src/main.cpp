#include <iostream>
#include <fstream>
#include <string>

#include <Runtime/Core/src/core.h>


std::string readShaderSource(const char* filePath) {
		std::string content;
		std::ifstream fileStream(filePath, std::ios::in);
		std::string line = "";

		while (!fileStream.eof()) {
			std::getline(fileStream, line);
			content.append(line + "\n");
		}

		fileStream.close();
		return content;
	}

int main(void) {
	AGE::Core::AGEApplication app;

	try {
		app.run(1280, 720, "AGE Sandbox (VULKAN)");
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
		return EXIT_FAILURE;
	}

	//std::string vertexShaderSource = readShaderSource("shaders\\vertexShader.glsl");
	//std::string fragmentShaderSource = readShaderSource("shaders\\fragmentShader.glsl");

	return EXIT_SUCCESS;
}
