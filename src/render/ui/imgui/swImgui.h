#pragma once
//#include <core/swGL.h>
#include <render/renderer.h>
#include <game/camera.h>
#include <game/EntityHandler.h>
#include <GLFW/glfw3.h>

namespace sage {

	class swImGui{
	public:
		static void createContext(GLFWwindow* window);
		static void cleanContext();

		static void startFrame();
		static void endFrame();

		static void fetchViewportExtents(unsigned int& w, unsigned int& h) { w = vpWidth; h = vpHeight; }

		static void demo();

		static void drawViewportWindow(Camera& camera, Renderer& mainRenderer);
		
		static void drawHierarchyWindow(const char* sceneName, entityHandler& scene);
		static void drawInspectorWindow(const char* sceneName, entityHandler& scene);
		static void statisticsWindow(float deltatime, float wDeltatime);

	private:

		static unsigned int vpWidth;
		static unsigned int vpHeight;
	};
}