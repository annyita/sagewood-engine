#pragma once

#include <core/swGL.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <window/swWindow.h>

#include <game/camera.h>

#include <game/EntityHandler.h>

#include <render/shader/Shader.h>

#include <render/buffer/UBO.h>

#include <game/voxel/vxGame.h>

#include <render/object/texture2Darray.h>
#include <render/object/cubemap.h>
#include <render/object/texture3D.h>

namespace sage {

	class Renderer{
	public:

		enum renderers {
		none = 0,
		forward = 1,
		deferred = 2
		};

		//Renderer(Window& window, entityHandler& eh, vxGame& game); // 
		Renderer(Window& window, entityHandler& eh); // 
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
		void drawSceneDeffered();
		void drawEntites(Shader& shader);
		void drawEntitesVelocity(Shader& shader);
		void drawEntitiesVoxelize(int cascadeIndex, int msaaSamples);
		void renderPostProcess(GLuint colour, GLuint depth);
		void presentToRenderTarget(GLuint TID, glm::vec3 clearColour);

		void generateVolumeMips(int cascadeIndex, int mipcount);

		Window& mainWindow;
		entityHandler& scene;

		// dbg
		Shader dbgCubeForward;

		// vx
		//vxGame& mainVxGame;
		//Shader chunkShader;

		Cubemap* skybox;
		//Texture3D* vxVolume;

		renderers currentRenderer = renderers::none;
		// UBOS

		struct generalUBOData {
			float time;
			float priorTime;
			float deltatime; 
			int frame; 
			uint64_t blueNoiseHandle;
			uint64_t bayerMatrixHandle;
		};

		generalUBOData generalData{};

		struct uboCameraData {
			glm::mat4 camMatrix;
			glm::mat4 prevCamMatrix;
			glm::mat4 invProjection;
			glm::mat4 projection;
			glm::mat4 prevProjection;
			glm::mat4 invPrevProjection;
			glm::mat4 invView;
			glm::mat4 view;
			glm::mat4 prevView;
			glm::mat4 invPrevView;
			glm::vec4 position;
			glm::vec4 orientation;
			glm::vec2 scaledCurrentJitter;
			glm::vec2 scaledPreviousJitter;
		};

		uboCameraData CameraData{};

		UBO generalUBO{};
		UBO cameraUBO{};

		Texture2D* bluenoise;
		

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

		GLuint compFBO;
		GLuint compColour;
		Shader compShader;

		void createComposite(int width, int height);
		void resizeComposite(int width, int height);
		void destroyComposite();

		Shader modelShader;
		Shader gbufferBackgroundShader;
		// forward

		void createForward();
		void destroyForward();

		void createDeferred(int width, int height);
		void destroyDeffered();

		GLuint deferredLightingFBO;
		GLuint deferredLightingColour;
		Shader deferredLightingShader;
		bool deferredLightingPassCreated = false;

		void createDefferedLightingPass(int width, int height);
		void deleteDefferedLightingPass();
		void resizeDefferedLightingPass(int width, int height);
		void drawDefferedLightingPass(GLuint albedo, GLuint normal, GLuint depth, GLuint position, GLuint arm, GLuint emission, GLuint SSAO);
};
}