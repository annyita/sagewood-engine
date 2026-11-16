#include "swApp.h"

#include <iostream>

#include <render/object/Mesh.h>
#include <util/time.h>
#include <render/object/Model.h>
#include <render/renderer.h>
#include <game/EntityHandler.h>

#include <render/manager/modelManager.h>

#include <util/UUID.h>

#include <render/ui/imgui/swImgui.h>
#include <util/swShortcuts.h>


namespace sage {

	application::application() {
		if (!gladLoadGL(glfwGetProcAddress)) {
			std::cerr << "Failed to initialize GLAD" << std::endl;
			return;
		}

		mainWindow.setWindowIcon("Asset/Texture/missing.png");
		mainWindow.setVSync(false);
	}

	application::~application() {
		scene.destroy();
	}

	void application::run() {

		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		/**/

		mainRenderer.createContext();
		mainRenderer.createBuffers();
		mainRenderer.setRenderer(Renderer::renderers::forward, width, height);

		swImGui::createContext(mainWindow.getWindowPointer());

		//mainWorld.generate(12345678910);
	    mainWorld.setSeed(UUID::returnHandle());
		mainWorld.allocateChunks(8, 16, 16);

		float ac = 0.0f;

		camera.far = 1000.0f;

		mainRenderer.doCustomVPScaling = true;// custom vp scaling for imgui

		GLFWwindow* windowPointer = mainWindow.getWindowPointer();

		std::thread workerThread(&application::workerThreadRun, this, windowPointer);

		//GLAD_GL_ARB_bindless_texture what if like on init we tested to see if like lets say
		// these extentions where valid and if not loaded a fallback path

		// gameloop
		while (!mainWindow.shouldClose()){
			glfwPollEvents();
			Time::updateTimer(Time::mainTimer);

			camera.physicsUpdate(glm::vec3(0.0, -9.81, 0.0), Time::mainTimer.deltatime);
			camera.Inputs(windowPointer, Time::mainTimer.deltatime);
			camera.inputsMouse(windowPointer);

			mainRenderer.handleResize(camera);

			camera.updateMatrix();

			mainWorld.updateChunks(camera.position);
			mainWorld.uploadChunkQueue();

			mainRenderer.updateGeneralUBO(Time::mainTimer.time, Time::mainTimer.priorTime, Time::mainTimer.deltatime, Time::mainTimer.frame);
			mainRenderer.updateCameraUBO(camera);
     		mainRenderer.draw();

			swImGui::startFrame();

			//swImGui::demo();
			swImGui::drawViewportWindow(camera, mainRenderer);
			swImGui::drawHierarchyWindow("Scene Hierarchy", scene);
			swImGui::drawInspectorWindow("Scene Inspector", scene);
			swImGui::statisticsWindow(Time::mainTimer.deltatime, Time::workerTimer.deltatime);
			swImGui::endFrame();

			glfwSwapBuffers(windowPointer);

			unsigned int nwidth = 1, nheight = 1;
			swImGui::fetchViewportExtents(nwidth, nheight);
			//mainWindow.getExtents(width, height);

			sageShortcuts::update(windowPointer, mainRenderer, camera, 10, Time::mainTimer.deltatime, nwidth, nheight);
		}
		// retreve thread
		workerThread.join();
		
		// end
		mainWorld.destroy();

		swImGui::cleanContext();

		// destroy resources and wipe renderer
		mainRenderer.deleteContext();
		mainRenderer.wipeBuffers();
		//mainRenderer.setRenderer(Renderer::renderers::none, 1, 1);

	}
	
	void application::workerThreadRun(GLFWwindow* window){
		float workerAccumulator = 0.0f;

		while (!mainWindow.shouldClose()) {
			Time::updateTimer(Time::workerTimer);

			// for now i should try and generate a chunk on this thread, and then upload the mesh on the main thread, this should be a good test to see if it works
			// i should do this by either having an array on indicies, or looping over all and checking a flag to see if they need to be uploaded

			mainWorld.regenerateChunks(mainWorld.getPlayerSnappedPos());

			//workerAccumulator += Time::workerTimer.deltatime;

			//if (workerAccumulator > 1.0 / 30.0) {
			//	workerAccumulator = 0.0f;

			//	mainWorld.regenerateChunks(mainWorld.getPlayerSnappedPos());

			//}

		}
	}
}