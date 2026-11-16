#pragma once

#include <render/renderer.h>
#include <game/camera.h>
#include <GLFW/glfw3.h>

namespace sage {
	class sageShortcuts{
	public:

		static void update(GLFWwindow* window, Renderer& mainRenderer, Camera& mainCamera, float rate, float deltatime, int width, int height);

	private:

		static float accumulator;

	};

}