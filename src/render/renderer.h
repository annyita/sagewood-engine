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

#include <render/object/cubemap.h>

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

		void setRenderer(renderers renderer, int width, int height);

		void createContext();
		void deleteContext();

		void createBuffers();
		void wipeBuffers();

		// boolean returns wasResized
		bool handleResize(Camera& camera);
		void resize(Camera& camera, int width, int height);

		void updateGeneralUBO(float time, float priorTime, float deltatime, int frame);
		void updateCameraUBO(Camera& camera);

		void draw();

		int width = 0, height = 0;

		// currently post process but may be post ui in the future
		GLuint getOutputTexture() const { return postProcessTexture; };

		//sets the scaling of the viewport based on either the window or the imgui viewport
		//false = normal scaling | true = viewport scaling (imgui)
		bool doCustomVPScaling = false;

	private:

		void drawSceneForward();
		void drawSceneGbuffer();

		Window& mainWindow;
		entityHandler& scene;

		// dbg
		Shader dbgCubeForward;

		// vx
		vxWorld& mainWorld;
		Shader chunkShader;
		Texture2Darray* VoxelAlbedos;
		Texture2Darray* VoxelNormals;

		Cubemap* skybox;

		renderers currentRenderer = renderers::none;
		// UBOS

		struct generalUBOData {
			float time;
			float priorTime;
			float deltatime; 
			int frame; 
		};

		generalUBOData generalData{};

		struct uboCameraData {
			glm::mat4 camMatrix;
			glm::mat4 invProjection;
			glm::mat4 projection;
			glm::mat4 invView;
			glm::mat4 view;
			glm::vec4 position;
			glm::vec4 orientation;
		};

		uboCameraData CameraData{};

		UBO generalUBO{};
		UBO cameraUBO{};
		

		// render target
		GLuint postProcessFBO; // render target should be allocated no matter
		GLuint postProcessTexture;

		GLuint forwardFBO;
		GLuint fwColourTexture;
		GLuint dwDepthTexture;
		
		Shader postProcessShader;
		Shader renderTargetShader;

		void createPostProcessTarget(int width, int height);
		void resizePostProcessTarget(int width, int height);
		void destroyPostProcessTarget();

		// forward

		Shader forwardShader;

		void createForward();
		void destroyForward();
	};
}