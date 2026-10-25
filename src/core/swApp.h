#pragma once

#include <core/swGL.h>
#include <glm/glm.hpp>

#include <window/swWindow.h>
#include <render/renderer.h>

#include <game/camera.h>
#include <game/EntityHandler.h>

namespace sage {

	class application
	{
	public:

		static constexpr int width = 1920;
		static constexpr int height = 1080;

		application();
		~application();

		application(const application&) = delete;
		application& operator=(const application&) = delete;

		void run();

	private:

		Window mainWindow{ width, height, "Sagewood Engine" };
		Camera camera{ width, height, glm::vec3(0.0)};
		entityHandler scene{};
		Renderer mainRenderer{ mainWindow, scene };
	};
}