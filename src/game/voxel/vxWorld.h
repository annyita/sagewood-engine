#pragma once

#include <vector>
#include <game/voxel/subChunk.h>
#include <game/voxel/chunk.h>
#include <render/shader/Shader.h>

#include <mutex>
#include <memory>
#include <map>
//#include <unordered_map>

namespace sage {

	class vxWorld{
	public:

		//std::mutex chunkMutex;

		vxWorld();
		~vxWorld();

		vxWorld(const vxWorld&) = delete;
		vxWorld& operator=(const vxWorld&) = delete;

		void setSeed(uint64_t seed) { this->seed = seed; }
		void allocateChunks(int renderDistance, int chunkArea, int chunkBounds);

		void destroy();
		
		void generateMeshes();
		void uploadMeshes();
		void wipeMeshes();
		void wipeWorldData();

		void generateMesh(int index);
		void uploadMesh(int index);
		void wipeMesh(int index);

		//void lightChunk(int chunkIndex, int steps);
		//void lightblock(int blockIndex, int chunkIndex, int steps);

		void draw(Shader& shader);

		int findChunkWithPos(glm::vec3 position);
		bool traceVXscene(glm::vec3 position, glm::vec3 direction, float stepSize, int steps, int& chunkIndex, int& blockIndex);

		void updateChunks(glm::vec3 playerPosition);

		//glm::vec2 getPlayerSnappedPos() const { return lastPlayerSnapedPos; }
		glm::vec3 getPlayerSnappedPos() const { return lastPlayerSnapedPos; }

		void regenerateChunks(glm::vec3 playerChunkPos);
		void uploadChunkQueue();

		std::vector<SubChunk> chunks;
		//std::vector<Chunk> chunks;

	private:

		int renderDistance = 4;
		int chunkArea = 16;
		int chunkBounds = 16;
		float chunkRenderDistance = 0.0f;

		uint64_t seed;

		//glm::vec2 lastPlayerSnapedPos = glm::vec2(0.0);
		glm::vec3 lastPlayerSnapedPos = glm::vec3(0.0);

		// position, indice
		//std::unordered_map<glm::vec3, int> chunkMap;

	};

}