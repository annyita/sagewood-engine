#pragma once

#include <GLFW/glfw3.h>

#include <string>

namespace sage {

	class Window{
	public:
		Window(int w, int h, std::string name);
		~Window();

		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;
	
		bool wasWindowResized() { return frameBufferResized; }
		void resetWindowResizedFlag() { frameBufferResized = false; }

		void getExtents(int& w, int& h) { w = width; h = height; }
		bool shouldClose() { return glfwWindowShouldClose(window); }

		void setWindowIcon(const char* path);

		void setVSync(bool enabled);

		GLFWwindow* getWindowPointer() { return window; };

	private:
		static void framebufferResizedCallback(GLFWwindow* window, int width, int height);
		void initWindow();

		int width;
		int height;
		bool frameBufferResized = false;

		std::string	windowName;

		GLFWwindow* window;

	};

}