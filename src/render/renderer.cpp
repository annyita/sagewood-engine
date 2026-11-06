#include "renderer.h"
#include <render/manager/modelManager.h>
#include <render/renderUtils/RenderQuad.h>
#include <util/UUID.h> // temp
#include <render/pipelines/ssao.h>

namespace sage {
	//  
	Renderer::Renderer(Window& window, entityHandler& eh, vxWorld& world) : mainWindow{ window }, scene{ eh }, mainWorld(world) {
		// pretty sure inits too soon compared to glfw, glad and stuff so dont put opengl specific stuff in here
	}

	Renderer::~Renderer(){
	}

	void Renderer::setRenderer(renderers renderer){

		int width = 1, height = 1;
		mainWindow.getExtents(width, height);

		// just for now recreate renderTarget 
		destroyRenderTarget();
		createRenderTarget(width, height);

		// recreate ssao too
		ssao::cleanupSSAO();
		ssao::createSSAO(width, height);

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

	void Renderer::createBuffers(){
		RenderQuad::init();

		// generate UBOs
		cameraUBO.create(GL_DYNAMIC_DRAW, sizeof(uboCameraData));
		cameraUBO.bind(0); // set binding to 0

		
		VoxelAlbedos = new Texture2Darray();

		std::vector<std::string> vxWorld = {
			"Asset/Texture/missing.png",
			"Asset/Texture/dirt.png",
			"Asset/Texture/grassside.png",
			"Asset/Texture/grasstop.png",
			"Asset/Texture/stone.png",
			"Asset/Texture/snow.png"
		};

		VoxelAlbedos->argument.hasMipmaps = true;
		VoxelAlbedos->argument.flipVertical = true;
		VoxelAlbedos->argument.TEXTURE_MIN_FILTER = GL_NEAREST_MIPMAP_NEAREST;
		VoxelAlbedos->argument.TEXTURE_MAX_FILTER = GL_NEAREST;

		VoxelAlbedos->create(vxWorld, "albedo", 16, 16, 0);
		/**/
	}

	void Renderer::wipeBuffers(){
		// wipe ubos
		cameraUBO.Delete();

		// will force to deallocate everything
		setRenderer(renderers::none);
		destroyRenderTarget(); // call this here temp

		ssao::cleanupSSAO(); // this too

		RenderQuad::Delete();

		
		VoxelAlbedos->Delete();

		delete VoxelAlbedos;
		VoxelAlbedos = nullptr;
		/**/
	}

	void Renderer::handleResize(Camera& camera){

		if (!mainWindow.wasWindowResized()) return;

		mainWindow.getExtents(width, height);
		glViewport(0, 0, width, height);
		camera.SetViewportSize(width, height);

		resizeRenderTarget(width, height);
		ssao::resize(width, height);

		mainWindow.resetWindowResizedFlag();

	}

	void Renderer::draw(Camera& camera){

		// prep ubos
		CameraData.camMatrix = camera.cameraMatrix;
		CameraData.invProjection = camera.invProjection;
		CameraData.invView = camera.invView;
		CameraData.position = glm::vec4(camera.position, 1.0);

		// update buffers
		cameraUBO.update(&CameraData, sizeof(uboCameraData));

		// clear render target
		glBindFramebuffer(GL_FRAMEBUFFER, renderTargetID);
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

		chunkShader.Activate();
		chunkShader.setHandleui64ARB("vxALB", VoxelAlbedos->fetchTextureHandle());
		mainWorld.draw(chunkShader);

		ssao::drawReconstructed(depthTexture);
		
		// end of main draw
		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		// I hate opengl for making me have to do these between passes
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glEnable(GL_CULL_FACE);

		// clear backbuffer
		glClearColor(0.26f, 0.49f, 1.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glEnable(GL_FRAMEBUFFER_SRGB);
	
		// should draw to renderquad, do pingpong if post processing and using imgui

		// probably need shader to be bound

		renderTargetShader.Activate();

		renderTargetShader.setTexture2D(0, renderTargetTexture);
		renderTargetShader.setTexture2D(1, depthTexture);
		renderTargetShader.setTexture2D(2, ssao::ssaoBlurColour);

		RenderQuad::draw();

	}

	void Renderer::drawSceneForward(){
		//return;
		forwardShader.Activate();

		for (auto& ent : scene.entities) {
			
			if (!ent.render.doRender) continue;

			switch (ent.render.renderType){
				case entityHandler::type_model:
					// validate index < probably do these outside of the draw function on dirty to save on performance
					modelManager::validateIndexID(ent.render.renderIndex, ent.render.renderid);
					//if (!modelManager::isIndexValid(ent.render.renderIndex)) {
					//	std::cout << "out of bounds - ind: " << ent.render.renderIndex << std::endl;
					//	continue;
					//}

					// draw
					modelManager::draw(forwardShader, ent.transform.matrix, ent.render.renderIndex);

				break;
			default:
				break;
			}
		}
	}

	void Renderer::createRenderTarget(int width, int height){
		glGenFramebuffers(1, &renderTargetID);
		glBindFramebuffer(GL_FRAMEBUFFER, renderTargetID);
		// GEN TEX and bind tex to fbo
		glGenTextures(1, &renderTargetTexture);
		glBindTexture(GL_TEXTURE_2D, renderTargetTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, renderTargetTexture, 0);

		glGenTextures(1, &depthTexture);
		glBindTexture(GL_TEXTURE_2D, depthTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthTexture, 0);

		//glGenRenderbuffers(1, &renderTargetRBO);
		//glBindRenderbuffer(GL_RENDERBUFFER, renderTargetRBO);
		//glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
		//glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, renderTargetRBO);

		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		renderTargetShader.LoadShader("Asset/Shader/generic/renderquad.vert", "Asset/Shader/post/renderTarget.frag");
	}

	void Renderer::resizeRenderTarget(int width, int height){
		glBindTexture(GL_TEXTURE_2D, renderTargetTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, NULL);
		glBindTexture(GL_TEXTURE_2D, 0);

		glBindTexture(GL_TEXTURE_2D, depthTexture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, NULL);
		glBindTexture(GL_TEXTURE_2D, 0);


		// update renderbuffer texture
		//glBindRenderbuffer(GL_RENDERBUFFER, renderTargetRBO);
		//glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);
		//glBindRenderbuffer(GL_RENDERBUFFER, 0);

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void Renderer::destroyRenderTarget(){
		glDeleteFramebuffers(1, &renderTargetID);
		glDeleteTextures(1, &renderTargetTexture);
		glDeleteTextures(1, &depthTexture);
		glDeleteRenderbuffers(1, &renderTargetRBO);
		renderTargetShader.Delete();
	}

	void Renderer::createForward(){

		std::cout << "Forward pipeline initialization" << std::endl;

		forwardShader.LoadShader("Asset/Shader/demo.vert", "Asset/Shader/demo.frag");

		chunkShader.LoadShader("Asset/Shader/vxRaster.vert", "Asset/Shader/vxRaster.frag");
	}

	void Renderer::destroyForward(){
		std::cout << "Forward pipeline deinitialization" << std::endl;

		forwardShader.Delete();

		chunkShader.Delete();
	}

}