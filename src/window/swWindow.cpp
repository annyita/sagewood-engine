#include "swWindow.h"
#include <stb/stb_image.h>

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

	void Window::setWindowIcon(const char* path){
		int iconW, iconH;
		int iconChannels;
		stbi_set_flip_vertically_on_load(false);

		unsigned char* pixelsIcon = stbi_load(path, &iconW, &iconH, &iconChannels, STBI_rgb_alpha);

		GLFWimage Iconinages[1];
		Iconinages[0].width = iconW;
		Iconinages[0].height = iconH;
		Iconinages[0].pixels = pixelsIcon;

		glfwSetWindowIcon(window, 1, Iconinages);

		stbi_image_free(pixelsIcon);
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
		glfwWindowHint(GLFW_SRGB_CAPABLE, GLFW_TRUE);

		window = glfwCreateWindow(width, height, windowName.c_str(), nullptr, nullptr);

		glfwMakeContextCurrent(window);
		glfwSetWindowUserPointer(window, this);
		glfwSetFramebufferSizeCallback(window, framebufferResizedCallback);
	}

}