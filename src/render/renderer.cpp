#include "renderer.h"
#include <render/manager/modelManager.h>
#include <render/renderUtils/RenderQuad.h>
#include <util/UUID.h> // temp
#include <render/pipelines/ssao.h>
#include <render/pipelines/gbuffer.h>
#include <render/pipelines/hbuffer.h>
#include <render/renderUtils/debugCube.h>
#include <util/transform.h>

#include <render/pipelines/swrt/voxel/voxelize.h>
#include <util/imageWrite.h>

#include <render/pipelines/swrt/voxel/vxgi.h>

namespace sage {
	//  
	//Renderer::Renderer(Window& window, entityHandler& eh, vxGame& game) : mainWindow{ window }, scene{ eh }, mainVxGame(game) {
	Renderer::Renderer(Window& window, entityHandler& eh) : mainWindow{ window }, scene{ eh } {
		// pretty sure inits too soon compared to glfw, glad and stuff so dont put opengl specific stuff in here
	}

	Renderer::~Renderer(){
	}

	void Renderer::setRenderer(renderers renderer, int width, int height){
		//int width = 1, height = 1;
		//mainWindow.getExtents(width, height);

		// change these two later

		destroyComposite();
		createComposite(width, height);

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
			destroyDeffered();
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
			createDeferred(width, height);
			break;
		default:
			break;
		}

	}

	// empty for now, intended for imgui but maybe its better to seperate imgui from the renderer

	void Renderer::createContext(){
		bluenoise = new Texture2D();
		bluenoise->create("Asset/Texture/LDR_RGBA_0.png", "noise", 0);
		generalData.blueNoiseHandle = bluenoise->fetchTextureHandle();
	}

	void Renderer::deleteContext(){
		bluenoise->Delete();
		delete bluenoise;
		bluenoise = nullptr;
		generalData.blueNoiseHandle = 0;
	}

	void Renderer::createBuffers(){
		RenderQuad::init();
		dbgCube::create();

		generalUBO.create(GL_DYNAMIC_DRAW, sizeof(generalData));
		generalUBO.bind(0);

		// generate UBOs
		cameraUBO.create(GL_DYNAMIC_DRAW, sizeof(uboCameraData));
		cameraUBO.bind(1); // set binding to 1

		swLights::create(0);

		//mainVxGame.createRenderResources();
		/**/

		skybox = new Cubemap(); // Asset/Cubemap/clearsky/ subway /bistro
		skybox->create("Asset/Cubemap/clearsky/", "Skybox.json", "skybox", 0);

		//vxVolume = new Texture3D();
		//vxVolume->argument.TEXTURE_MIN_FILTER = GL_NEAREST_MIPMAP_NEAREST;
		//vxVolume->argument.TEXTURE_MAG_FILTER = GL_NEAREST;
		//vxVolume->createImage(512, 512, 512, "voxel", 0, GL_RGBA8);
	}

	void Renderer::wipeBuffers(){
		// wipe ubos
		generalUBO.Delete();
		cameraUBO.Delete();

		swLights::destroy();

		// will force to deallocate everything
		setRenderer(renderers::none, 1, 1);
		destroyComposite();
		destroyPostProcessTarget(); // call this here temp

		//mainVxGame.destroyRenderResources();

		ssao::cleanupSSAO(); // this too

		RenderQuad::Delete();
		dbgCube::Delete();

		skybox->Delete();

		delete skybox;
		skybox = nullptr;

		//delete vxVolume;
		//vxVolume = nullptr;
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
		this->width = width;
		this->height = height;

		glViewport(0, 0, width, height);
		camera.SetViewportSize(width, height);

		resizeComposite(width, height);
		resizePostProcessTarget(width, height);
		ssao::resize(width, height);
		gbuffer::resize(width, height);
		hbuffer::resize(width, height);
		resizeDefferedLightingPass(width, height);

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
		CameraData.camMatrix = camera.standardCM.cameraMatrix;
		CameraData.prevCamMatrix = camera.previousCM.cameraMatrix;
		CameraData.invProjection = camera.standardCM.invProjection;
		CameraData.projection = camera.standardCM.projection;
		CameraData.prevProjection = camera.previousCM.projection;
		CameraData.invPrevProjection = camera.previousCM.invProjection;
		CameraData.invView = camera.standardCM.invView;
		CameraData.view = camera.standardCM.view;
		CameraData.prevView = camera.previousCM.view;
		CameraData.invPrevView = camera.previousCM.invView;
		CameraData.position = glm::vec4(camera.position, 1.0);
		CameraData.orientation = glm::vec4(camera.Orientation, 1.0);
		CameraData.scaledCurrentJitter = camera.scaledCurrentJitter;
		CameraData.scaledPreviousJitter = camera.scaledPreviousJitter;
		// update buffers
		cameraUBO.update(&CameraData, sizeof(uboCameraData));

		vxgi::updateClips(camera.position);
	}

	void Renderer::draw(){

		switch (currentRenderer){
		case sage::Renderer::none: break;
		case sage::Renderer::forward:  drawSceneForward();  break;
		case sage::Renderer::deferred: drawSceneDeffered(); break;
		default: break;
		}

		// post process
		presentToRenderTarget(postProcessTexture, glm::vec3(0.471f, 0.655f, 1.0f) * 0.5f);

		// for velocity buffer typically
		scene.capturePriorTransforms();
	}

	void Renderer::drawSceneForward(){
		// dbg remove later please
		//dbgCube::uploadDrawWireFrame(transform::trsToTransformMatrix(glm::vec3(0.0), glm::vec3(0.0), glm::vec3(5.0)));

		// clear post process target
		glBindFramebuffer(GL_FRAMEBUFFER, forwardFBO);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glEnable(GL_CULL_FACE);
		glEnable(GL_FRAMEBUFFER_SRGB);

		//return;
		modelShader.Activate();
		modelShader.setHandleui64ARB("skybox", skybox->fetchTextureHandle());

		drawEntites(modelShader);

		// this little chunk and dbgcube draw is gonna needed to be moved to forward or have the shader switch out

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glEnable(GL_CULL_FACE);

		//chunkShader.Activate();
		//chunkShader.setHandleui64ARB("skybox", skybox->fetchTextureHandle());
		//mainVxGame.drawForward(chunkShader);

		// might be nice if we capture these in an fbo and place in pp
		dbgCubeForward.Activate();
		dbgCube::draw(dbgCubeForward);
		glDisable(GL_CULL_FACE);
		dbgCube::drawWireframe(dbgCubeForward, 2.5);
		glEnable(GL_CULL_FACE);

		// post process start
		ssao::drawReconstructed(dwDepthTexture);
		// present
		renderPostProcess(fwColourTexture, dwDepthTexture);
	}

	void Renderer::drawSceneDeffered(){
		drawEntitiesVoxelize(0, 0);
		drawEntitiesVoxelize(1, 0);
		drawEntitiesVoxelize(2, 0);
		drawEntitiesVoxelize(3, 0);

		voxelize::endCapture(width, height);

		generateVolumeMips(0, 4);
		generateVolumeMips(1, 4);
		generateVolumeMips(2, 4);
		generateVolumeMips(3, 4);

		//FlouraImageWrite::writeImage3DToDiskPNG(vxID, vxVolume->width, vxVolume->height, vxVolume->depth, "Asset/Texture/VOXELVOLUME.png", GL_RGBA, GL_UNSIGNED_BYTE, 4);

		//dbgCube::uploadDrawWireFrame(transform::trsToTransformMatrix(glm::vec3(0.0), glm::vec3(0.0), glm::vec3(20.0)));

		// clear post process target
		glBindFramebuffer(GL_FRAMEBUFFER, gbuffer::gFBO);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

		// finally, either the background quad or skybox
		glDepthFunc(GL_LEQUAL);

		gbufferBackgroundShader.Activate();
		RenderQuad::draw();

		//glDepthFunc(GL_LESS);

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glEnable(GL_CULL_FACE);
		glEnable(GL_FRAMEBUFFER_SRGB);

		// draws
		modelShader.Activate();
		drawEntitesVelocity(modelShader);

		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glEnable(GL_CULL_FACE);


		//chunkShader.Activate();
		//chunkShader.setHandleui64ARB("skybox", skybox->fetchTextureHandle());
		//mainVxGame.drawForward(chunkShader);

		// post process start
		ssao::drawReconstructed(gbuffer::gDepth);

		drawDefferedLightingPass(
			gbuffer::gAlbedo,
			gbuffer::gNormal,
			gbuffer::gDepth,
			gbuffer::gPosition,
			gbuffer::gSpecular,
			gbuffer::gEmission,
			ssao::ssaoBlurColour
		);

		// comp

		// should be some kind of composite pass first
		glBindFramebuffer(GL_FRAMEBUFFER, compFBO);
		//compColour
		compShader.Activate();
		compShader.setTexture2D(0, deferredLightingColour); // gbuffer::gAlbedo
		compShader.setTexture2D(1, gbuffer::gDepth);
		//compShader.setTexture2D(2, ssao::ssaoBlurColour);
		compShader.setTexture2D(2, hbuffer::hColour);
		compShader.setTexture2D(3, gbuffer::gVelocity);

		RenderQuad::draw();

		hbuffer::captureHistory(compColour);

		// comp

		// present
		renderPostProcess(compColour, gbuffer::gDepth);

	}

	void Renderer::drawEntites(Shader& shader){
		for (auto& ent : scene.entities) {

			if (!ent.render.doRender) continue;

			switch (ent.render.renderType) {
			case entityHandler::type_model:

				if (ent.render.doCullFace) glEnable(GL_CULL_FACE);
				else                       glDisable(GL_CULL_FACE);

				// validate index < probably do these outside of the draw function on dirty to save on performance
				modelManager::validateIndexID(ent.render.renderIndex, ent.render.renderid);
				//if (!modelManager::isIndexValid(ent.render.renderIndex)) {
				//	std::cout << "out of bounds - ind: " << ent.render.renderIndex << std::endl;
				//	continue;
				//}

				modelManager::draw(shader, ent.transform.matrix, ent.render.renderIndex);

				break;
			default:
				break;
			}
		}
	}

	void Renderer::drawEntitesVelocity(Shader& shader){
		for (auto& ent : scene.entities) {

			if (!ent.render.doRender) continue;

			switch (ent.render.renderType) {
			case entityHandler::type_model:

				if (ent.render.doCullFace) glEnable(GL_CULL_FACE);
				else                       glDisable(GL_CULL_FACE);

				// validate index < probably do these outside of the draw function on dirty to save on performance
				modelManager::validateIndexID(ent.render.renderIndex, ent.render.renderid);
				//if (!modelManager::isIndexValid(ent.render.renderIndex)) {
				//	std::cout << "out of bounds - ind: " << ent.render.renderIndex << std::endl;
				//	continue;
				//}

				modelManager::draw(shader, ent.transform.matrix, ent.transform.lastMatrix, ent.render.renderIndex);

				break;
			default:
				break;
			}
		}
	}

	// so a good idea would to be have model extents and test if touching the voxelized volume before drawing
	void Renderer::drawEntitiesVoxelize(int cascadeIndex, int msaaSamples){
		// setup capture

		glm::vec3 vxPos = glm::vec3(vxgi::positionScale[cascadeIndex]);
		glm::vec3 vxScale(glm::vec3(vxgi::positionScale[cascadeIndex].w));

		GLuint vxAlbID = vxgi::albedoVolume[cascadeIndex]->fetchID();
		
		voxelize::clearVolume(vxAlbID, GL_RGBA, GL_FLOAT);
		
		voxelize::beginCapture(vxgi::albedoVolume[cascadeIndex]->width, vxgi::albedoVolume[cascadeIndex]->depth, msaaSamples);
		voxelize::activateModelShader(
			vxPos, vxScale,
			voxelize::computeVolumeOrthoMatrixX(vxPos, vxScale),
			voxelize::computeVolumeOrthoMatrixY(vxPos, vxScale),
			voxelize::computeVolumeOrthoMatrixZ(vxPos, vxScale)
		);

		// draw models
		/**/
		for (auto& ent : scene.entities) {

			if (!ent.render.doRender) continue;

			switch (ent.render.renderType) {
			case entityHandler::type_model:

				if (ent.render.doCullFace) glEnable(GL_CULL_FACE);
				else                       glDisable(GL_CULL_FACE);

				// validate index < probably do these outside of the draw function on dirty to save on performance
				modelManager::validateIndexID(ent.render.renderIndex, ent.render.renderid);
				//if (!modelManager::isIndexValid(ent.render.renderIndex)) {
				//	std::cout << "out of bounds - ind: " << ent.render.renderIndex << std::endl;
				//	continue;
				//}
				voxelize::capture(*modelManager::models[ent.render.renderIndex].model, ent.transform.matrix, vxAlbID);

				break;
			default:
				break;
			}
		}
		glMemoryBarrier(GL_TEXTURE_FETCH_BARRIER_BIT | GL_SHADER_IMAGE_ACCESS_BARRIER_BIT | GL_TEXTURE_UPDATE_BARRIER_BIT);
	}

	void Renderer::renderPostProcess(GLuint colour, GLuint depth){

		// true post process 
		glBindFramebuffer(GL_FRAMEBUFFER, postProcessFBO);
		glClear(GL_COLOR_BUFFER_BIT);

		// ill set these here for the render passes
		glEnable(GL_FRAMEBUFFER_SRGB);
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LESS);
		glEnable(GL_CULL_FACE);

		postProcessShader.Activate();

		postProcessShader.setTexture2D(0, colour);
		postProcessShader.setTexture2D(1, depth);
		postProcessShader.setTexture2D(2, ssao::ssaoBlurColour);

		RenderQuad::draw();
	}

	void Renderer::presentToRenderTarget(GLuint TID, glm::vec3 clearColour){
		// back buffer draw / present

		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		// clear backbuffer
		glClearColor(clearColour.x, clearColour.y, clearColour.z, 1.0f); // 0.26f, 0.49f, 1.0f, 1.0f
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// needs to bind the postproccess colour
		renderTargetShader.Activate();
		renderTargetShader.setTexture2D(0, TID);

		RenderQuad::draw();
	}

	void Renderer::generateVolumeMips(int cascadeIndex, int mipcount){
		GLuint vxAlbID = vxgi::albedoVolume[cascadeIndex]->fetchID();

		voxelize::mipVolume(mipcount, vxgi::albedoVolume[cascadeIndex]->width,   vxgi::albedoVolume[cascadeIndex]->height,   vxgi::albedoVolume[cascadeIndex]->depth, vxAlbID);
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

		//postProcessShader.LoadShader("Asset/Shader/generic/renderquad.vert", "Asset/Shader/post/postProcess.frag");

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
		//postProcessShader.Delete();

		//////////////////////////////////

		glDeleteFramebuffers(1, &postProcessFBO);
		glDeleteTextures(1, &postProcessTexture);
		renderTargetShader.Delete();
	}


	void Renderer::createComposite(int width, int height) {
		glGenFramebuffers(1, &compFBO);
		glBindFramebuffer(GL_FRAMEBUFFER, compFBO);
		// GEN TEX and bind tex to fbo
		glGenTextures(1, &compColour);
		glBindTexture(GL_TEXTURE_2D, compColour);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, compColour, 0);

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void Renderer::resizeComposite(int width, int height) {
		glBindTexture(GL_TEXTURE_2D, compColour);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, NULL);
	}

	void Renderer::destroyComposite() {
		glDeleteFramebuffers(1, &compFBO);
		glDeleteTextures(1, &compColour);

		compFBO = 0;
		compColour = 0;
	}

	void Renderer::createForward(){
		std::cout << "Forward pipeline initialization" << std::endl;

		modelShader.LoadShader("Asset/Shader/forward.vert", "Asset/Shader/forward.frag");

		//chunkShader.LoadShader("Asset/Shader/voxel/vxForward.vert", "Asset/Shader/voxel/vxForward.frag");

		dbgCubeForward.LoadShader("Asset/Shader/dbg/dbgcube.vert", "Asset/Shader/dbg/dbgcube.frag");


		std::vector<shaderDefineArgument> vertexPermutations;
		std::vector<shaderDefineArgument> fragmentPermutations = { { "renderer", "0" } };

		postProcessShader.LoadShader("Asset/Shader/generic/renderquad.vert", "Asset/Shader/post/postProcess.frag", vertexPermutations, fragmentPermutations);
	}

	void Renderer::destroyForward(){
		std::cout << "Forward pipeline deinitialization" << std::endl;

		modelShader.Delete();

		//chunkShader.Delete();

		dbgCubeForward.Delete();

		postProcessShader.Delete();
	}

	void Renderer::createDeferred(int width, int height){
		std::cout << "Deferred pipeline initialization" << std::endl;
		
		gbufferBackgroundShader.LoadShader("Asset/Shader/gbufferBackground.vert", "Asset/Shader/gbufferBackground.frag");

		modelShader.LoadShader("Asset/Shader/deffered.vert", "Asset/Shader/deffered.frag");

		//chunkShader.LoadShader("Asset/Shader/voxel/vxDeffered.vert", "Asset/Shader/voxel/vxDeffered.frag");
		compShader.LoadShader("Asset/Shader/generic/renderquad.vert", "Asset/Shader/post/composition.frag");

		std::vector<shaderDefineArgument> vertexPermutations;
		std::vector<shaderDefineArgument> fragmentPermutations = { { "renderer", "1" } };

		postProcessShader.LoadShader("Asset/Shader/generic/renderquad.vert", "Asset/Shader/post/postProcess.frag", vertexPermutations, fragmentPermutations);

		gbuffer::create(width, height);
		hbuffer::create(width, height);

		createDefferedLightingPass(width, height);
	
		voxelize::create();

		vxgi::create();
	}

	void Renderer::destroyDeffered(){
		std::cout << "Deferred pipeline deinitialization" << std::endl;

		gbufferBackgroundShader.Delete();

		modelShader.Delete();

		//chunkShader.Delete();
		compShader.Delete();

		postProcessShader.Delete();

		gbuffer::Delete();
		hbuffer::Delete();

		deleteDefferedLightingPass();

		voxelize::destroy();

		vxgi::destroy();
	}

	void Renderer::createDefferedLightingPass(int width, int height){
		glGenFramebuffers(1, &deferredLightingFBO);
		glBindFramebuffer(GL_FRAMEBUFFER, deferredLightingFBO);
		// GEN TEX and bind tex to fbo
		glGenTextures(1, &deferredLightingColour);
		glBindTexture(GL_TEXTURE_2D, deferredLightingColour);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, NULL);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, deferredLightingColour, 0);

		glBindFramebuffer(GL_FRAMEBUFFER, 0);

		deferredLightingPassCreated = true;

		deferredLightingShader.LoadShader("Asset/Shader/generic/renderquad.vert", "Asset/Shader/deffered/defferedLightingPass.frag");
	}

	void Renderer::deleteDefferedLightingPass(){
		glDeleteFramebuffers(1, &deferredLightingFBO);
		glDeleteTextures(1, &deferredLightingColour);

		deferredLightingFBO = 0;
		deferredLightingColour = 0;

		deferredLightingPassCreated = false;

		deferredLightingShader.Delete();
	}

	void Renderer::resizeDefferedLightingPass(int width, int height){
		if (!deferredLightingPassCreated) return;
		glBindTexture(GL_TEXTURE_2D, deferredLightingColour);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGB, GL_FLOAT, NULL);
	}

	void Renderer::drawDefferedLightingPass(GLuint albedo, GLuint normal, GLuint depth, GLuint position, GLuint arm, GLuint emission, GLuint SSAO){
		glBindFramebuffer(GL_FRAMEBUFFER, deferredLightingFBO);
		glClear(GL_COLOR_BUFFER_BIT);

		deferredLightingShader.Activate();

		deferredLightingShader.setHandleui64ARB("skybox", skybox->fetchTextureHandle());

		deferredLightingShader.setTexture2D(0, albedo);
		deferredLightingShader.setTexture2D(1, normal);
		deferredLightingShader.setTexture2D(2, depth);
		deferredLightingShader.setTexture2D(3, position);
		deferredLightingShader.setTexture2D(4, arm);
		deferredLightingShader.setTexture2D(5, emission);
		deferredLightingShader.setTexture2D(6, SSAO);


		// more hard written trash shhhh
		//deferredLightingShader.setTexture3D(6, vxgi::albedoVolume[0]->fetchID());

		//deferredLightingShader.setVec3("vxPosition", glm::vec3(vxgi::positionScale[0]));
		//deferredLightingShader.setVec3("vxScale", glm::vec3(vxgi::positionScale[0].w));

		
		std::array<uint64_t, 4> albedoHandles;
		for (size_t i = 0; i < 4; i++){
			albedoHandles[i]   = vxgi::albedoVolume[i]->fetchTextureHandle();
		}
		/**/
		
		// 64-v-ARB for vector 
		glUniformHandleui64vARB(glGetUniformLocation(deferredLightingShader.getID(), "albedoVolumes"), 4, albedoHandles.data());
		glProgramUniform4fv(deferredLightingShader.getID(), glGetUniformLocation(deferredLightingShader.getID(), "positionScales"), 4, glm::value_ptr(vxgi::positionScale[0]));

		RenderQuad::draw();

		//glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

}