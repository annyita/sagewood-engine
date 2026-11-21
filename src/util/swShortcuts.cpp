#include "swShortcuts.h"

namespace sage {

	float sageShortcuts::accumulator;

	void sageShortcuts::update(GLFWwindow* window, Renderer& mainRenderer, Camera& mainCamera, float rate, float deltatime, int width, int height){
		accumulator += deltatime;
	
		if (accumulator > 1.0 / rate) {
			accumulator = 0.0;

			if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_F3) == GLFW_PRESS) {
				mainRenderer.setRenderer(Renderer::renderers::none, 1, 1);
			}


			if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_F3) == GLFW_PRESS) {
				mainRenderer.setRenderer(Renderer::renderers::forward, width, height);
				mainCamera.doJitter = false;
			}


			if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_F3) == GLFW_PRESS) {
				mainRenderer.setRenderer(Renderer::renderers::deferred, width, height);
				mainCamera.doJitter = true;
			}

			if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_F3) == GLFW_PRESS) {
				mainCamera.dynamicComponent.simulated = !mainCamera.dynamicComponent.simulated;
				if (!mainCamera.dynamicComponent.simulated) mainCamera.dynamicComponent.velocity = glm::vec3(0.0);
			}

			if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS && glfwGetKey(window, GLFW_KEY_F3) == GLFW_PRESS) {
				mainCamera.position = glm::vec3(0.0);
			}


		}

	}

}