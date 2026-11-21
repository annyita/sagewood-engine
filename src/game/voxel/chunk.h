#pragma once

#include <render/shader/Shader.h>
#include <game/voxel/subChunk.h>

#include <vector>
// todo

namespace sage {

	class Chunk{
	public:

		struct subChunkExternalData {
			SubChunk subChunk;
			int yheight = 0;
		};

		struct chunkData {
			std::vector<subChunkExternalData> subchunks;
			int chunkArea = 16;
			int chunkBounds = 16;
			int chunkHeight = 0;
			//int worldDepth = -60; // all good for now we'll just span from 0
			bool meshReady = false;
			bool generated = false;
			glm::ivec2 chunkPosition = glm::ivec2(0); // xz
		};
		chunkData data;

		Chunk();
		~Chunk();

		//Chunk(const Chunk&) = delete;
		//Chunk& operator=(const Chunk&) = delete;

		int findChunkWithPos(glm::vec3 position);

		// lets just have this as the allocation and deallocation
		void create(int chunkHeight, int chunkArea, int chunkBounds);
		void deleteMesh();

		void deleteBuffers();
		void deleteMeshDataOnly();
		void deleteChunkData();

		void generateChunk(glm::ivec2 position, uint64_t seed);
		void generateMesh();
		void uploadMesh();

		void draw(Shader& shader);

	private:


	};
}