#include "swWindow.h"

namespace sage {

	Window::Window(int w, int h, std::string name) {
		this->width = w;
		this->height = h;

		this->windowName = name;

		initWindow();
	}
	
	Window::~Window(){
		glfwDestroyWindow(window);
		glfwTerminate();
	}

	void Window::setVSync(bool enabled){
		glfwSwapInterval(enabled ? 1 : 0); //Toggles Vsync
	}

	void Window::framebufferResizedCallback(GLFWwindow* window, int width, int height){
		auto swWindow = reinterpret_cast<Window*>(glfwGetWindowUserPointer(window));
		swWindow->frameBufferResized = true;
		swWindow->width = width;
		swWindow->height = height;
	}

	void Window::initWindow(){
		glfwInit();

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4), glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		glfwWindowHint(GLFW_RESIZABLE, 1);
		glfwWindowHint(GLFW_MAXIMIZED, 0);
		glfwWindowHint(GLFW_DEPTH_BITS, 32);
		//glfwWindowHint(GLFW_SRGB_CAPABLE, GLFW_TRUE);

		window = glfwCreateWindow(width, height, windowName.c_str(), nullptr, nullptr);

		glfwMakeContextCurrent(window);
		glfwSetWindowUserPointer(window, this);
		glfwSetFramebufferSizeCallback(window, framebufferResizedCallback);
	}

}