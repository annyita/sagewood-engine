#include "vxGame.h"
#include <util/transform.h>
#include <render/renderUtils/debugCube.h>

namespace sage {
	vxGame::vxGame(){
	
	}

	vxGame::~vxGame(){
	
	}

	void vxGame::createRenderResources(){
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
	}

	void vxGame::destroyRenderResources(){
		VoxelAlbedos->Delete();

		delete VoxelAlbedos;
		VoxelAlbedos = nullptr;

		VoxelNormals->Delete();

		delete VoxelNormals;
		VoxelNormals = nullptr;
		/**/
	}

	void vxGame::createWorld(uint64_t seed){
		mainWorld.setSeed(seed);
		mainWorld.allocateChunks(8, 16, 16);
	}

	void vxGame::destroyWorld(){
		mainWorld.destroy();
	}

	void vxGame::drawForward(Shader& shader){
		shader.setHandleui64ARB("vxALB", VoxelAlbedos->fetchTextureHandle());
		shader.setHandleui64ARB("vxNRM", VoxelNormals->fetchTextureHandle());
		mainWorld.draw(shader);
	}

	void vxGame::update(GLFWwindow* window, glm::vec3 cameraPosition, glm::vec3 cameraOrientation){
		// here for now
		int chunkIndex = -2; int blockIndex = -2;
		// to be safe 0.5 stepsize with 10 steps making 5.0 range
		mainWorld.traceVXscene(cameraPosition, cameraOrientation, 1.0, 5, chunkIndex, blockIndex);
		if (chunkIndex >= 0 && blockIndex >= 0) {

			/**/
			SubChunk& subchunk = mainWorld.chunks[chunkIndex];

			glm::vec3 ncpositon = glm::vec3(subchunk.getLocationFromChunkIndex(blockIndex, subchunk.data.chunkArea) + subchunk.data.chunkPosition) + glm::vec3(0.5f);
			dbgCube::uploadDrawWireFrame(transform::trsToTransformMatrix(ncpositon, glm::vec3(0.0), glm::vec3(1.05)));

			if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_1) == GLFW_PRESS) {
				subchunk.data.blocks[blockIndex].blockID = Block::air;
				subchunk.deleteMesh();
				subchunk.generateMesh();
				subchunk.uploadMesh();
				//mainWorld.chunks[chunkIndex]->data.generated = false;
			}

		}

		//dbgCube::uploadDrawWireFrame(glm::mat4(1.0));
	}

	void vxGame::updateRender(glm::vec3 cameraPosition){
		mainWorld.updateChunks(cameraPosition);
		mainWorld.uploadChunkQueue();
	}

	void vxGame::updateWorker(){
		mainWorld.regenerateChunks(mainWorld.getPlayerSnappedPos());
	}

}