#include "chunk.h"

namespace sage {
	Chunk::Chunk(){
	
	}

	Chunk::~Chunk(){
		deleteMesh();
	}
	
	int Chunk::findChunkWithPos(glm::vec3 position){
		for (size_t i = 0; i < data.subchunks.size(); i++) {
			// if we did not hit

			float halfsize = static_cast<float>(data.chunkArea) * 0.5;
			if (!Collision::AABBvsPoint(data.subchunks[i].subChunk.data.chunkPosition, glm::vec3(halfsize), position).isHit) continue;

			return i;
		}
		return -1;
	}

	void Chunk::create(int chunkHeight, int chunkArea, int chunkBounds){
		data.chunkHeight = chunkHeight;
		data.chunkArea   = chunkArea;
		data.chunkBounds = chunkBounds;
		data.subchunks.clear();
		//data.subchunks.reserve(chunkHeight); // should span from zero

		for (int i = 0; i < chunkHeight; i++) {
			data.subchunks.emplace_back();
			data.subchunks.back().yheight = i * chunkBounds;
			data.subchunks.back().subChunk.create(chunkArea, chunkBounds);
		}

	}

	void Chunk::deleteMesh(){
		for (auto& chunk : data.subchunks) {
			chunk.subChunk.deleteMesh();
		}
		data.subchunks.clear(); // << consider not clearing this and leaving allocated.
	}

	void Chunk::deleteBuffers(){
		for (auto& chunk : data.subchunks) {
			chunk.subChunk.deleteBuffers();
		}
	}

	void Chunk::deleteMeshDataOnly(){
		for (auto& chunk : data.subchunks) {
			chunk.subChunk.deleteMeshDataOnly();
		}
	}

	void Chunk::deleteChunkData(){
		for (auto& chunk : data.subchunks) {
			chunk.subChunk.deleteChunkData();
		}
		data.generated = false;
	}

	// this just generates the chunk, doesnt generate the mesh or upload it
	void Chunk::generateChunk(glm::ivec2 position, uint64_t seed){
		data.chunkPosition = position;

		deleteMesh();

		for (int i = 0; i < data.subchunks.size(); i++){
			glm::ivec3 np = glm::ivec3(position.x, data.subchunks[i].yheight, position.y);
			data.subchunks[i].subChunk.generateChunk(np, seed);// would be nice to move this out of subchunk
		}
		data.chunkPosition = position;

		data.generated = true;
	}

	void Chunk::generateMesh(){
		for (auto& chunk : data.subchunks) {
			chunk.subChunk.generateMesh();
		}

		data.meshReady = true;
	}

	void Chunk::uploadMesh(){
		for (auto& chunk : data.subchunks) {
			chunk.subChunk.uploadMesh();
		}
		data.meshReady = false;
	}

	void Chunk::draw(Shader& shader){
		for (auto& chunk : data.subchunks){
			chunk.subChunk.draw(shader);
		}
	}

}