#include "swApp.h"

#include <iostream>

#include <render/object/Mesh.h>
#include <util/time.h>
#include <render/object/Model.h>
#include <render/renderer.h>
#include <game/EntityHandler.h>

#include <render/manager/modelManager.h>

namespace sage {

	application::application() {
		if (!gladLoadGL(glfwGetProcAddress)) {
			std::cerr << "Failed to initialize GLAD" << std::endl;
			return;
		}

		mainWindow.setVSync(false);
	}

	application::~application() {
		scene.destroy();
	}

	void application::run() {

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glEnable(GL_CULL_FACE);

		mainRenderer.createBuffers();
		mainRenderer.setRenderer(Renderer::renderers::forward);

		entityHandler::entity bistro;
		bistro.render.renderid = modelManager::create("Asset/Model/sponzacrytek/sponza.obj");
		bistro.render.renderType = entityHandler::type_model;
		bistro.render.doRender = true;

		scene.create(std::move(bistro)); // move reference instead of copying
		scene.transform(0);

		/**/

		float ac = 0.0f;

		GLFWwindow* windowPointer = mainWindow.getWindowPointer();
		while (!mainWindow.shouldClose()){
			glfwPollEvents();
			Time::updateTimer(Time::mainTimer);
			camera.Inputs(windowPointer, Time::mainTimer.deltatime);
			camera.inputsMouse(windowPointer);

			mainRenderer.handleResize(camera);

			camera.updateMatrix();

     		mainRenderer.draw(camera);

			glfwSwapBuffers(windowPointer);

 			ac += Time::mainTimer.deltatime;

			if (ac > 1.0 / 10.0) {
				ac = 0.0;
				//std::cout << "f" << std::endl;
				//if (glfwGetKey(windowPointer, GLFW_KEY_R) == GLFW_PRESS && glfwGetKey(windowPointer, GLFW_KEY_F3) == GLFW_PRESS) {
				//	scene.remove(0);
				//}

				if (glfwGetKey(windowPointer, GLFW_KEY_1) == GLFW_PRESS && glfwGetKey(windowPointer, GLFW_KEY_F3) == GLFW_PRESS) {
					mainRenderer.setRenderer(Renderer::renderers::none);
				}


				if (glfwGetKey(windowPointer, GLFW_KEY_2) == GLFW_PRESS && glfwGetKey(windowPointer, GLFW_KEY_F3) == GLFW_PRESS) {
					mainRenderer.setRenderer(Renderer::renderers::forward);
				}


				if (glfwGetKey(windowPointer, GLFW_KEY_3) == GLFW_PRESS && glfwGetKey(windowPointer, GLFW_KEY_F3) == GLFW_PRESS) {
					mainRenderer.setRenderer(Renderer::renderers::deferred);
				}
				
			}
		}
	}
}