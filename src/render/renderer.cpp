#include "renderer.h"
#include <render/manager/modelManager.h>
#include <render/renderUtils/RenderQuad.h>
#include <util/UUID.h> // temp
#include <render/pipelines/ssao.h>
#include <render/renderUtils/debugCube.h>
#include <util/transform.h>

namespace sage {
	//  
	Renderer::Renderer(Window& window, entityHandler& eh, vxWorld& world) : mainWindow{ window }, scene{ eh }, mainWorld(world) {
		// pretty sure inits too soon compared to glfw, glad and stuff so dont put opengl specific stuff in here
	}

	Renderer::~Renderer(){
	}

	void Renderer::setRenderer(renderers renderer, int width, int height){
		//int width = 1, height = 1;
		//mainWindow.getExtents(width, height);

		// change these two later

		// just for now recreate PostProcessTarget 
		destroyPostProcessTarget();
		createPostProcessTarget(width, height);

		// recreate ssao too just for now
		ssao::cleanupSSAO();
		ssao::createSSAO(width, height);

		// change these two later

		// before we set current render, we should use what current renderer already is to unallocate the buffers
		switch (currentRenderer){
		case sage::Renderer::none:
			break;
		case sage::Renderer::forward:
			destroyForward();
			break;
		case sage::Renderer::deferred:
			
			break;
		default:
			break;
		}

		currentRenderer = renderer;

		// bunch of initialization code probably for the buffers
		switch (currentRenderer) {
		case sage::Renderer::none:
			break;
		case sage::Renderer::forward:
			createForward();
			break;
		case sage::Renderer::deferred:
			
			break;
		default:
			break;
		}

	}

	// empty for now, intended for imgui but maybe its better to seperate imgui from the renderer

	void Renderer::createContext(){
	}

	void Renderer::deleteContext(){
	}

	void Renderer::createBuffers(){
		RenderQuad::init();
		dbgCube::create();

		generalUBO.create(GL_DYNAMIC_DRAW, sizeof(generalData));
		generalUBO.bind(0);

		// generate UBOs
		cameraUBO.create(GL_DYNAMIC_DRAW, sizeof(uboCameraData));
		cameraUBO.bind(1); // set binding to 1

		
		VoxelAlbedos = new Texture2Darray();

		std::vector<std::string> vxAlb = {
			"Asset/Texture/albedo/missing.png",
			"Asset/Texture/albedo/dirt.png",
			"Asset/Texture/albedo/grassside3.png",
			"Asset/Texture/albedo/grasstop.png",
			"Asset/Texture/albedo/stone.png",
			"Asset/Texture/albedo/snow.png",
			"Asset/Texture/albedo/shortgrass.png"
		};

		VoxelAlbedos->argument.hasMipmaps = true;
		VoxelAlbedos->argument.flipVertical = true;
		VoxelAlbedos->argument.TEXTURE_MIN_FILTER = GL_NEAREST_MIPMAP_NEAREST;
		VoxelAlbedos->argument.TEXTURE_MAG_FILTER = GL_NEAREST;

		VoxelAlbedos->create(vxAlb, "albedo", 16, 16, 0);

		VoxelNormals = new Texture2Darray();

		std::vector<std::string> vxNrm = {
			"Asset/Texture/normal/missingnrm.png",
			"Asset/Texture/normal/dirtnrm.png",
			"Asset/Texture/normal/grasssidenrm.png",
			"Asset/Texture/normal/grasstopnrm.png",
			"Asset/Texture/normal/stonenrm.png",
			"Asset/Texture/normal/snownrm.png",
			"Asset/Texture/normal/shortgrassnrm.png"
		};

		VoxelNormals->argument.hasMipmaps = true;
		VoxelNormals->argument.flipVertical = true;
		VoxelNormals->argument.TEXTURE_MIN_FILTER = GL_NEAREST_MIPMAP_NEAREST;
		VoxelNormals->argument.TEXTURE_MAG_FILTER = GL_NEAREST;

		VoxelNormals->create(vxNrm, "normal", 16, 16, 0);
		/**/

		skybox = new Cubemap();
		skybox->create("Asset/Cubemap/clearsky/", "Skybox.json", "skybox", 0);
	}

	void Renderer::wipeBuffers(){
		// wipe ubos
		generalUBO.Delete();
		cameraUBO.Delete();

		// will force to deallocate everything
		setRenderer(renderers::none, 1, 1);
		destroyPostProcessTarget(); // call this here temp

		ssao::cleanupSSAO(); // this too

		RenderQuad::Delete();
		dbgCube::Delete();

		VoxelAlbedos->Delete();

		delete VoxelAlbedos;
		VoxelAlbedos = nullptr;

		VoxelNormals->Delete();

		delete VoxelNormals;
		VoxelNormals = nullptr;
		/**/

		skybox->Delete();

		delete skybox;
		skybox = nullptr;
	}

	bool Renderer::handleResize(Camera& camera){
		// if the window wasnt resized or has custom scaling
		if (!mainWindow.wasWindowResized() || doCustomVPScaling) return false;

		mainWindow.getExtents(width, height);
		resize(camera, width, height);

		mainWindow.resetWindowResizedFlag();

		return true;
	}

	void Renderer::resize(Camera& camera, int width, int height){
		glViewport(0, 0, width, height);
		camera.SetViewportSize(width, height);

		resizePostProcessTarget(width, height);
		ssao::resize(width, height);
	}

	void Renderer::updateGeneralUBO(float time, float priorTime, float deltatime, int frame){
		generalData.time = time;
		generalData.priorTime = priorTime;
		generalData.deltatime = deltatime;
		generalData.frame = frame;
		generalUBO.update(&generalData, sizeof(generalUBOData));
	}

	void Renderer::updateCameraUBO(Camera& camera){
		// prep ubos
		CameraData.camMatrix = camera.cameraMatrix;
		CameraData.invProjection = camera.invProjection;
		CameraData.projection = camera.projection;
		CameraData.invView = camera.invView;
		CameraData.view = camera.view;
		CameraData.position = glm::vec4(camera.position, 1.0);
		CameraData.orientation = glm::vec4(camera.Orientation, 1.0);

		// update buffers
		cameraUBO.update(&CameraData, sizeof(uboCameraData));
	}

	void Renderer::draw(){
		// here for now
		int chunkIndex = -2; int blockIndex = -2;
		// to be safe 0.5 stepsize with 10 steps making 5.0 range
		mainWorld.traceVXscene(CameraData.position, CameraData.orientation, 1.0, 5, chunkIndex, blockIndex);
		if (chunkIndex >= 0 && blockIndex >= 0) {
			glm::vec3 ncpositon = glm::vec3(mainWorld.chunks[chunkIndex]->getLocationFromChunkIndex(blockIndex, mainWorld.chunks[chunkIndex]->data.chunkArea) + mainWorld.chunks[chunkIndex]->data.chunkPosition) + glm::vec3(0.5f);
			dbgCube::uploadDrawWireFrame(transform::trsToTransformMatrix(ncpositon, glm::vec3(0.0), glm::vec3(1.05)));

			if (glfwGetMouseButton(mainWindow.getWindowPointer(), GLFW_MOUSE_BUTTON_1) == GLFW_PRESS) {
				mainWorld.chunks[chunkIndex]->data.blocks[blockIndex].blockID = Block::air;
				mainWorld.chunks[chunkIndex]->deleteMesh();
				mainWorld.chunks[chunkIndex]->generateMesh();
				mainWorld.chunks[chunkIndex]->uploadMesh();
				//mainWorld.chunks[chunkIndex]->data.generated = false;
			}
			if (glfwGetMouseButton(mainWindow.getWindowPointer(), GLFW_MOUSE_BUTTON_2) == GLFW_PRESS) {
			}
		}
		//dbgCube::uploadDrawWireFrame(glm::mat4(1.0));

		// clear post process target
		glBindFramebuffer(GL_FRAMEBUFFER, forwardFBO);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glEnable(GL_CULL_FACE);

		//glDisable(GL_CULL_FACE);

		//glDisable(GL_FRAMEBUFFER_SRGB);

		glEnable(GL_FRAMEBUFFER_SRGB);
		/**/

		switch (currentRenderer){
		case sage::Renderer::none:
			break;
		case sage::Renderer::forward:
			drawSceneForward();
			break;
		case sage::Renderer::deferred:
			
			break;
		default:
			break;
		}

		// this little chunk and dbgcube draw is gonna needed to be moved to forward or have the shader switch out

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glEnable(GL_CULL_FACE);

		chunkShader.Activate();
		chunkShader.setHandleui64ARB("vxALB", VoxelAlbedos->fetchTextureHandle());
		chunkShader.setHandleui64ARB("vxNRM", VoxelNormals->fetchTextureHandle());
		chunkShader.setHandleui64ARB("skybox", skybox->fetchTextureHandle());
		mainWorld.draw(chunkShader);

		// temporary dbg with identy matrix
		//dbgCube::uploadDrawWireFrame(glm::mat4(1.0));

		dbgCubeForward.Activate();

		dbgCube::draw(dbgCubeForward);
		glDisable(GL_CULL_FACE);
		dbgCube::drawWireframe(dbgCubeForward, 2.5);
		glEnable(GL_CULL_FACE);

		ssao::drawReconstructed(dwDepthTexture);

		//
		////////////////////////////////
		// post process
		
		glBindFramebuffer(GL_FRAMEBUFFER, postProcessFBO);
		glClear(GL_COLOR_BUFFER_BIT);

		// ill set these here for the render passes
		glEnable(GL_FRAMEBUFFER_SRGB);
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glEnable(GL_CULL_FACE);

		postProcessShader.Activate();

		postProcessShader.setTexture2D(0, fwColourTexture);
		postProcessShader.setTexture2D(1, dwDepthTexture);
		postProcessShader.setTexture2D(2, ssao::ssaoBlurColour);

		RenderQuad::draw();

		// post process
		////////////////////////////////////
		// back buffer draw

		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		// clear backbuffer
		glm::vec3 sky = glm::vec3(0.471f, 0.655f, 1.0f) * 0.5f;
		glClearColor(sky.x, sky.y, sky.z, 1.0f); // 0.26f, 0.49f, 1.0f, 1.0f
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// needs to bind the postproccess colour
		renderTargetShader.Activate();
		renderTargetShader.setTexture2D(0, postProcessTexture);

		RenderQuad::draw();

		// back buffer draw
		//////////////////////////////////////
	}

	void Renderer::drawSceneForward(){
		//return;
		forwardShader.Activate();
		forwardShader.setHandleui64ARB("skybox", skybox->fetchTextureHandle());

		for (auto& ent : scene.entities) {
			
			if (!ent.render.doRender) continue;

			switch (ent.render.renderType){
				case entityHandler::type_model:

					if (ent.render.doCullFace) glEnable(GL_CULL_FACE);
					else                       glDisable(GL_CULL_FACE);

					// validate index < probably do these outside of the draw function on dirty to save on performance
					modelManager::validateIndexID(ent.render.renderIndex, ent.render.renderid);
					//if (!modelManager::isIndexValid(ent.render.renderIndex)) {
					//	std::cout << "out of bounds - ind: " << ent.render.renderIndex << std::endl;
					//	continue;
					//}

					modelManager::draw(forwardShader, ent.transform.matrix, ent.render.renderIndex);

				break;
			default:
				break;
			}
		}
	}

	void Renderer::drawSceneGbuffer(){
	
	}

	void Renderer::createPostProcessTarget(int width, int height){
		// this would be ideal for forward but make sure we change things for deffered 

		glGenFramebuffers(1, &forwardFBO);
		glBindFramebuffer(GL_FRAMEBUFFER, forwardFBO);
		// GEN TEX and bind tex to fbo
		glGenTextures(1, &fwColourTexture);
		glBindTexture(GL_TEXTURE_2D, fwColourTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, fwColourTexture, 0);

		glGenTextures(1, &dwDepthTexture);
		glBindTexture(GL_TEXTURE_2D, dwDepthTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, dwDepthTexture, 0);

		//glGenRenderbuffers(1, &renderTargetRBO);
		//glBindRenderbuffer(GL_RENDERBUFFER, renderTargetRBO);
		//glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
		//glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, renderTargetRBO);

		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		postProcessShader.LoadShader("Asset/Shader/generic/renderquad.vert", "Asset/Shader/post/postProcess.frag");

		////////////////////////////////

		// fbo
		glGenFramebuffers(1, &postProcessFBO);
		glBindFramebuffer(GL_FRAMEBUFFER, postProcessFBO);
		// tex
		glGenTextures(1, &postProcessTexture);
		glBindTexture(GL_TEXTURE_2D, postProcessTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, postProcessTexture, 0);
		//renderTargetFBO renderTargetTexture

		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		renderTargetShader.LoadShader("Asset/Shader/generic/renderquad.vert", "Asset/Shader/post/renderTarget.frag");
	}

	void Renderer::resizePostProcessTarget(int width, int height){
		glBindTexture(GL_TEXTURE_2D, fwColourTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, NULL);
		//glBindTexture(GL_TEXTURE_2D, 0);

		glBindTexture(GL_TEXTURE_2D, dwDepthTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, NULL);
		//glBindTexture(GL_TEXTURE_2D, 0);

		// update renderbuffer texture
		//glBindRenderbuffer(GL_RENDERBUFFER, renderTargetRBO);
		//glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
		//glBindRenderbuffer(GL_RENDERBUFFER, 0);

		glBindTexture(GL_TEXTURE_2D, postProcessTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, NULL);


		glBindTexture(GL_TEXTURE_2D, 0);
		//glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void Renderer::destroyPostProcessTarget(){
		glDeleteFramebuffers(1, &forwardFBO);
		glDeleteTextures(1, &fwColourTexture);
		glDeleteTextures(1, &dwDepthTexture);
		//glDeleteRenderbuffers(1, &postProcessRBO);
		postProcessShader.Delete();

		//////////////////////////////////

		glDeleteFramebuffers(1, &postProcessFBO);
		glDeleteTextures(1, &postProcessTexture);
		renderTargetShader.Delete();
	}

	void Renderer::createForward(){

		std::cout << "Forward pipeline initialization" << std::endl;

		forwardShader.LoadShader("Asset/Shader/demo.vert", "Asset/Shader/demo.frag");

		chunkShader.LoadShader("Asset/Shader/vxRaster.vert", "Asset/Shader/vxRaster.frag");

		dbgCubeForward.LoadShader("Asset/Shader/dbg/dbgcube.vert", "Asset/Shader/dbg/dbgcube.frag");
	}

	void Renderer::destroyForward(){
		std::cout << "Forward pipeline deinitialization" << std::endl;

		forwardShader.Delete();

		chunkShader.Delete();

		dbgCubeForward.Delete();
	}

}