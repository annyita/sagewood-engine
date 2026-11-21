#pragma once

#include "vxWorld.h"
#include <glm/glm.hpp>

#include <render/shader/Shader.h>
#include <render/object/texture2Darray.h>

namespace sage {

	class vxGame{
	public:
		vxGame();
		~vxGame();

		void createRenderResources();
		void destroyRenderResources();

		void createWorld(uint64_t seed);
		void destroyWorld();

		void drawForward(Shader& shader);

		void update(GLFWwindow* window, glm::vec3 cameraPosition, glm::vec3 cameraOrientation);
		void updateRender(glm::vec3 cameraPosition);
		void updateWorker();

		vxWorld mainWorld{};

		//Shader chunkShader;

		Texture2Darray* VoxelAlbedos;
		Texture2Darray* VoxelNormals;

	private:

	};
}