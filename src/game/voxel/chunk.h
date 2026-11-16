#pragma once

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
			glm::ivec2 chunkPosition = glm::ivec2(0); // xz
		};
		chunkData data;

		Chunk();
		~Chunk();

		//Chunk(const Chunk&) = delete;
		//Chunk& operator=(const Chunk&) = delete;

		// lets just have this as the allocation and deallocation
		void create(int chunkHeight, int chunkArea, int chunkBounds);
		void Delete();

		void DeleteMeshData();
		void DeleteChunkData();

		void generateChunk(glm::ivec2 position, uint64_t seed);
		void uploadChunk();

	private:


	};
}