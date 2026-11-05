#include "swApp.h"

#include <iostream>

#include <render/object/Mesh.h>
#include <util/time.h>
#include <render/object/Model.h>
#include <render/renderer.h>
#include <game/EntityHandler.h>

#include <render/manager/modelManager.h>

#include <util/UUID.h>

#include <render/pipelines/ssao.h>

namespace sage {

	application::application() {
		if (!gladLoadGL(glfwGetProcAddress)) {
			std::cerr << "Failed to initialize GLAD" << std::endl;
			return;
		}

		mainWindow.setWindowIcon("Asset/Texture/grassside.png");
		mainWindow.setVSync(false);
	}

	application::~application() {
		scene.destroy();
	}

	void application::run() {

		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		/**/

		mainRenderer.createBuffers();
		mainRenderer.setRenderer(Renderer::renderers::forward);

		entityHandler::entity bistro;
		bistro.render.renderid = modelManager::create("Asset/Model/sponzacrytek/sponza.obj");
		bistro.render.renderType = entityHandler::type_model;
		bistro.render.doRender = true;

		scene.create(std::move(bistro)); // move reference instead of copying
		scene.transform(0);

		//mainWorld.generate(12345678910);
		//mainWorld.setSeed(12345678910);
		//mainWorld.allocateChunks(4, 16, 16);

		float ac = 0.0f;

		camera.far = 1000.0f;

		/*
		std::vector<glm::vec3> ssaoKernels;
		std::vector<glm::vec3> ssaoNoise;
		ssao::generateSSAOAssets(ssaoKernels, ssaoNoise);
		// debug print
		for (size_t i = 0; i < ssaoKernels.size(); i++){
			std::cout << "kernel : " << (i+1)<< " : " << ssaoKernels[i].x << ", " << ssaoKernels[i].y << ", " << ssaoKernels[i].z << std::endl;
		}
		*/

		GLFWwindow* windowPointer = mainWindow.getWindowPointer();

		std::thread workerThread(&application::workerThreadRun, this, windowPointer);

		while (!mainWindow.shouldClose()){
			glfwPollEvents();
			Time::updateTimer(Time::mainTimer);
			camera.physicsUpdate(glm::vec3(0.0, -9.81, 0.0), Time::mainTimer.deltatime);
			camera.Inputs(windowPointer, Time::mainTimer.deltatime);
			camera.inputsMouse(windowPointer);

			mainRenderer.handleResize(camera);

			camera.updateMatrix();

			//mainWorld.updateChunks(camera.position);
			//mainWorld.uploadChunkQueue();

     		mainRenderer.draw(camera);

			glfwSwapBuffers(windowPointer);

 			ac += Time::mainTimer.deltatime;

			if (ac > 1.0 / 10.0) {
				ac = 0.0;

				if (glfwGetKey(windowPointer, GLFW_KEY_1) == GLFW_PRESS && glfwGetKey(windowPointer, GLFW_KEY_F3) == GLFW_PRESS) {
					mainRenderer.setRenderer(Renderer::renderers::none);
				}


				if (glfwGetKey(windowPointer, GLFW_KEY_2) == GLFW_PRESS && glfwGetKey(windowPointer, GLFW_KEY_F3) == GLFW_PRESS) {
					mainRenderer.setRenderer(Renderer::renderers::forward);
				}


				if (glfwGetKey(windowPointer, GLFW_KEY_3) == GLFW_PRESS && glfwGetKey(windowPointer, GLFW_KEY_F3) == GLFW_PRESS) {
					mainRenderer.setRenderer(Renderer::renderers::deferred);
				}

				if (glfwGetKey(windowPointer, GLFW_KEY_F) == GLFW_PRESS && glfwGetKey(windowPointer, GLFW_KEY_F3) == GLFW_PRESS) {
					camera.dynamicComponent.simulated = !camera.dynamicComponent.simulated;
					if (!camera.dynamicComponent.simulated) camera.dynamicComponent.velocity = glm::vec3(0.0);
				}

				if (glfwGetKey(windowPointer, GLFW_KEY_R) == GLFW_PRESS && glfwGetKey(windowPointer, GLFW_KEY_F3) == GLFW_PRESS) {
					camera.position = glm::vec3(0.0);
				}

				//if (glfwGetKey(windowPointer, GLFW_KEY_Q) == GLFW_PRESS) {
					//std::cout << "chunk index : " << mainWorld.findChunkWithPos(camera.position) << std::endl;
				//}

				
			}
		}
		// retreve thread
		workerThread.join();
		
		// end
		//mainWorld.destroy();
	}
	
	void application::workerThreadRun(GLFWwindow* window){
		float workerAccumulator = 0.0f;

		while (!mainWindow.shouldClose()) {
			Time::updateTimer(Time::workerTimer);
			// for now i should try and generate a chunk on this thread, and then upload the mesh on the main thread, this should be a good test to see if it works
			// i should do this by either having an array on indicies, or looping over all and checking a flag to see if they need to be uploaded

			//mainWorld.regenerateChunks(mainWorld.getPlayerSnappedPos());

			//workerAccumulator += Time::workerTimer.deltatime;

			//if (workerAccumulator > 1.0 / 5.0) {
			//	workerAccumulator = 0.0f;

			//	mainWorld.regenerateChunks(mainWorld.getPlayerSnappedPos());

			//}

		}
	}
}