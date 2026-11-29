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

#define editorEnabled 1;

// temporary
#include <render/manager/lights.h>

namespace sage {

	application::application() {
		if (!gladLoadGL(glfwGetProcAddress)) {
			std::cerr << "Failed to initialize GLAD" << std::endl;
			return;
		}

		mainWindow.setWindowIcon("Asset/Texture/swelogo.png");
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
		//mainRenderer.setRenderer(Renderer::renderers::forward, width, height);
		mainRenderer.setRenderer(Renderer::renderers::deferred, width, height);

		swImGui::createContext(mainWindow.getWindowPointer());

		//mainVxGame.createWorld(UUID::returnHandle());

		float ac = 0.0f;
		camera.far = 1000.0f;
		camera.doJitter = true;

		#if editorEnabled == 1
		mainRenderer.doCustomVPScaling = true;// custom vp scaling for imgui
		#endif

		entityHandler::entity erato;
		erato.name = "erato";
		//erato.transform.scale = glm::vec3(0.05f);
		erato.transform.scale = glm::vec3(1.0f);
		erato.render.renderType = entityHandler::type_model;
		//erato.render.renderid = modelManager::create("Asset/Model/erato/erato.obj");
		//erato.render.renderid = modelManager::create("Asset/Model/bistro/Bistro.gltf");
		//erato.render.renderid = modelManager::create("Asset/Model/subway/subway.gltf");
		erato.render.renderid = modelManager::create("Asset/Model/birdscene/modularBirdBatched.gltf");
		//erato.render.renderid = modelManager::create("Asset/Model/intel sponza converted/main_sponza.gltf");
		//
		erato.render.doCullFace = false;
		scene.create(std::move(erato));
		scene.transform(scene.entities.size() - 1);

		swLights::light newLight;
		//newLight.colourintensity = glm::vec4(1.0, 0.0, 0.0, 1.0);
		//newLight.type = 0;
		//newLight.positionRadius = glm::vec4(-5.0, 2.0, 0.0, 15.0);
		//swLights::createLight(newLight, 0);

		newLight.colourintensity = glm::vec4(1.0, 1.0, 1.0, 1.0) * 0.5f;
		newLight.type = 2;
		newLight.direction = glm::vec4(1.0f, 0.0f, 0.0f, 0.0);
		//swLights::createLight(newLight, 1);

		//swLights::upload();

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
			camera.updateHaltonJitter(0.7);
			camera.updateMatrix();

			//mainVxGame.updateRender(camera.position);
			//mainVxGame.update(windowPointer, camera.position, camera.Orientation);

			mainRenderer.updateGeneralUBO(Time::mainTimer.time, Time::mainTimer.priorTime, Time::mainTimer.deltatime, Time::mainTimer.frame);
			mainRenderer.updateCameraUBO(camera);
     		mainRenderer.draw();

			#if editorEnabled == 1

			swImGui::startFrame();

			//swImGui::demo();
			swImGui::drawViewportWindow(camera, mainRenderer);
			swImGui::drawHierarchyWindow("Scene Hierarchy", scene);
			swImGui::drawInspectorWindow("Scene Inspector", scene);
			swImGui::statisticsWindow(Time::mainTimer.deltatime, Time::workerTimer.deltatime);
			swImGui::endFrame();

			unsigned int nwidth = 1, nheight = 1;
			swImGui::fetchViewportExtents(nwidth, nheight);
			sageShortcuts::update(windowPointer, mainRenderer, camera, 10, Time::mainTimer.deltatime, nwidth, nheight);

			#endif

			glfwSwapBuffers(windowPointer);

			
		}
		// retreve thread
		workerThread.join();
		
		//mainVxGame.destroyWorld();

		swImGui::cleanContext();

		// destroy resources and wipe renderer
		mainRenderer.deleteContext();
		mainRenderer.wipeBuffers();
		//mainRenderer.setRenderer(Renderer::renderers::none, 1, 1);

	}
	
	void application::workerThreadRun(GLFWwindow* window){
		while (!mainWindow.shouldClose()) {
			Time::updateTimer(Time::workerTimer);

			//mainVxGame.updateWorker();

		}
	}
}