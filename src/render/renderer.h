#pragma once

#include <core/swGL.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <window/swWindow.h>

#include <game/camera.h>

#include <game/EntityHandler.h>

#include <render/shader/Shader.h>

#include <render/buffer/UBO.h>

#include <game/voxel/vxWorld.h>

#include <render/object/texture2Darray.h>

namespace sage {

	class Renderer{
	public:

		enum renderers {
		none = 0,
		forward = 1,
		deferred = 2
		};

		Renderer(Window& window, entityHandler& eh, vxWorld& world); // 
		~Renderer();

		Renderer(const Renderer&) = delete;
		Renderer& operator=(const Renderer&) = delete;

		void setRenderer(renderers renderer);

		void createBuffers();
		void wipeBuffers();

		void handleResize(Camera& camera);

		void draw(Camera& camera);

		int width = 0, height = 0;

	private:

		void drawSceneForward();

		Window& mainWindow;
		entityHandler& scene;

		// vx
		vxWorld& mainWorld;
		Shader chunkShader;
		Texture2Darray* VoxelAlbedos;

		renderers currentRenderer = renderers::none;
		// UBOS

		struct uboCameraData {
			glm::mat4 camMatrix;
			glm::mat4 invProjection;
			glm::mat4 invView;
			glm::vec4 position;
		};

		uboCameraData CameraData{};

		UBO cameraUBO{};

		// render target
		GLuint renderTargetID; // render target should be allocated no matter
		GLuint renderTargetTexture;
		GLuint depthTexture;
		GLuint renderTargetRBO;
		
		Shader renderTargetShader;

		void createRenderTarget(int width, int height);
		void resizeRenderTarget(int width, int height);
		void destroyRenderTarget();

		// forward

		Shader forwardShader;

		void createForward();
		void destroyForward();
	};
}