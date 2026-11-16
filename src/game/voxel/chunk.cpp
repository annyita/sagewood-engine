#include "chunk.h"

namespace sage {
	Chunk::Chunk(){
	
	}

	Chunk::~Chunk(){
		Delete();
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
		}

	}

	void Chunk::Delete(){
		for (int i = 0; i < data.subchunks.size(); i++){
			data.subchunks[i].subChunk.deleteMesh();
		}
		data.subchunks.clear(); // << consider not clearing this and leaving allocated.
	}

	void Chunk::DeleteMeshData(){
		for (int i = 0; i < data.subchunks.size(); i++) {
			data.subchunks[i].subChunk.deleteMeshDataOnly();
		}
	}

	void Chunk::DeleteChunkData(){
		for (int i = 0; i < data.subchunks.size(); i++) {
			data.subchunks[i].subChunk.deleteChunkData();
		}
	}

	// this just generates the chunk, doesnt generate the mesh or upload it
	void Chunk::generateChunk(glm::ivec2 position, uint64_t seed){
		data.chunkPosition = position;

		Delete();

		for (int i = 0; i < data.subchunks.size(); i++){
			glm::ivec3 np = glm::ivec3(position.x, data.subchunks[i].yheight, position.y);
			data.subchunks[i].subChunk.generateSubChunk(np, seed, data.chunkArea, data.chunkBounds);// would be nice to move this out of subchunk
		}
	}

	void Chunk::uploadChunk(){
		for (int i = 0; i < data.subchunks.size(); i++) {
			data.subchunks[i].subChunk.uploadMesh();
		}
	}

}