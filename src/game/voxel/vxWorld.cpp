#include "vxWorld.h"

#include <physics/collision.h>

#include <util/transform.h>

namespace sage {

	vxWorld::vxWorld(){

	}

	vxWorld::~vxWorld(){
		destroy();
	}
	
	void vxWorld::allocateChunks(int renderDistance, int chunkArea, int chunkBounds){
		destroy();
		this->renderDistance = renderDistance;
		this->chunkArea = chunkArea;
		this->chunkBounds = chunkBounds;
		this->chunkRenderDistance = float(renderDistance * chunkBounds);

		int diameter = 2 * renderDistance + 1;
		int dSquared = (diameter * diameter * diameter);
		//int dSquared = (diameter * diameter);
		chunks.reserve(dSquared);

		for (size_t i = 0; i < dSquared; i++) {
			chunks.emplace_back();
			chunks.back().create(chunkArea, chunkBounds); 
			//chunks.back().create(4, chunkArea, chunkBounds); // 4, 
		}
	}

	void vxWorld::destroy(){
		for (auto& nchunk : chunks) {
			nchunk.deleteMesh();
			nchunk.deleteChunkData();
		}
		chunks.clear();
	}

	void vxWorld::generateMeshes(){
		for (auto& nchunk : chunks) nchunk.generateMesh();
	}
	void vxWorld::uploadMeshes(){
		for (auto& nchunk : chunks) nchunk.uploadMesh();
	}
	void vxWorld::wipeMeshes() {
		for (auto& nchunk : chunks) nchunk.deleteMesh();
	}

	void vxWorld::wipeWorldData(){ 
		for (auto& nchunk : chunks) nchunk.deleteChunkData();
	}

	void vxWorld::generateMesh(int index){
		chunks[index].generateMesh();
	}

	void vxWorld::uploadMesh(int index) {
		chunks[index].uploadMesh();
	}


	void vxWorld::wipeMesh(int index){
		chunks[index].deleteMesh();
	}

	/*
	void vxWorld::lightChunk(int chunkIndex, int steps){
		for (size_t i = 0; i < chunks[chunkIndex].data.blocks.size(); i++){
			lightblock(i, chunkIndex, steps);
		}
	}

	void vxWorld::lightblock(int blockIndex, int chunkIndex, int steps){
		chunks[chunkIndex].data.blocks[blockIndex].lightlevel = 1.0f;

		glm::ivec3 location = chunks[chunkIndex].getLocationFromChunkIndex(blockIndex, chunks[chunkIndex].data.chunkArea);
		location.y += 1;

		int dummyChunk; int dummyBlock;
		if (!traceVXscene(location, glm::vec3(0.0f, 1.0f, 0.0f), 1.0, steps, dummyChunk, dummyBlock)) return;

		if (dummyChunk < 0 || dummyBlock < 0) return;

		chunks[chunkIndex].data.blocks[blockIndex].lightlevel = 0.0f;
	}
	*/

	void vxWorld::draw(Shader& shader){
		for (auto& vxchunks : chunks) {
			vxchunks.draw(shader);
		}
	}
	int vxWorld::findChunkWithPos(glm::vec3 position){
		for (size_t i = 0; i < chunks.size(); i++){
			// if we did not hit

			
			SubChunk &nsubchunk = chunks[i];

			float halfsize = static_cast<float>(nsubchunk.data.chunkBounds) * 0.5; // chunkArea
			if (!Collision::AABBvsPoint(nsubchunk.data.chunkPosition, glm::vec3(halfsize), position).isHit) continue;
			/*

			Chunk& nChunk = chunks[i];
			float halfsize = static_cast<float>(nChunk.data.chunkArea) * 0.5;
			if (!Collision::AABBvsPoint(glm::vec3(nChunk.data.chunkPosition.x, 0.0, nChunk.data.chunkPosition.y), glm::vec3(halfsize), position).isHit) continue;
			*/
			return i;
		}
		return -1; // none found
	}

	bool vxWorld::traceVXscene(glm::vec3 position, glm::vec3 direction, float stepSize, int steps, int& chunkIndex, int& blockIndex){
		// default values
		chunkIndex = -1;
		blockIndex = -1;
		/**/
		glm::vec3 raypos = position + direction * glm::vec3(0.01);
		for (int i = 0; i < steps; i++){

			// collison test stuff
			int currentChunkInd = findChunkWithPos(raypos);

			if (currentChunkInd < 0){
				raypos += direction * stepSize;
				continue; // invalid chunk, didnt hit anything
			}

			SubChunk& nsubchunk = chunks[currentChunkInd];
			//Chunk& nChunk = chunks[currentChunkInd];

			glm::ivec3 localIntRP = glm::ivec3(glm::floor(raypos) ) - nsubchunk.data.chunkPosition;


			int currentblockInd = nsubchunk.getIndexFromChunkLocation(localIntRP.x, localIntRP.y, localIntRP.z, chunks[currentChunkInd].data.chunkArea);

			if (currentblockInd < 0) {
				raypos += direction * stepSize;
				continue;
			}

			if (chunks[currentChunkInd].isAir(currentblockInd)) {
				raypos += direction * stepSize;
				continue;
			}
			// hit something
			chunkIndex = currentChunkInd;
			blockIndex = currentblockInd;

			return true;
		}
		
		// didnt hit anything
		return false;
	}

	void vxWorld::updateChunks(glm::vec3 playerPosition) {
		//std::lock_guard<std::mutex> lock(chunkMutex);

		//glm::vec3 tNP = transform::snapToGrid(playerPosition, float(chunkBounds));
		//glm::vec2 NP(tNP.x, tNP.z);

		glm::vec3 NP = transform::snapToGrid(playerPosition, float(chunkBounds));

		if (lastPlayerSnapedPos == NP) return; // no need to update
		lastPlayerSnapedPos = NP;

		for (int i = 0; i < chunks.size(); i++){
			float dist = glm::distance(NP, glm::vec3(chunks[i].data.chunkPosition));
			//float dist = glm::distance(NP, glm::vec2(chunks[i].data.chunkPosition.x, chunks[i].data.chunkPosition.y));
			if (dist < chunkRenderDistance) continue; // if we are inside render distance, we can just continue

			chunks[i].deleteMesh();
			chunks[i].deleteChunkData();
			//chunkMap.erase(chunks[i]->data.chunkPosition); // probably would hit another chunk in rare cases but thats fine for now
		}

		//regenerateChunks(lastPlayerSnapedPos);
	}

	void vxWorld::regenerateChunks(glm::vec3 playerChunkPos){
		//std::lock_guard<std::mutex> lock(chunkMutex);
		bool anyAlreadyGenerated = false;
		for (int i = 0; i < chunks.size(); i++) {

			SubChunk& nChunk = chunks[i];
			//Chunk& nChunk = chunks[i];

			if (!nChunk.data.generated) continue; // skip if not generated

			// outside distance check, if we are outside the render distance, we can just continue
			float dist = glm::distance(playerChunkPos, glm::vec3(nChunk.data.chunkPosition));
			//float dist = glm::distance(playerChunkPos, glm::vec2(nChunk.data.chunkPosition.x, nChunk.data.chunkPosition.y));
			if (dist > chunkRenderDistance) continue;

			anyAlreadyGenerated = true;

			
			/*
			glm::vec2 rightPos = glm::vec2(nChunk.data.chunkPosition) + glm::vec2(chunkBounds, 0.0);
			glm::vec2 leftPos = glm::vec2(nChunk.data.chunkPosition) - glm::vec2(chunkBounds, 0.0);

			glm::vec2 frontPos = glm::vec2(nChunk.data.chunkPosition) + glm::vec2(0.0, chunkBounds);
			glm::vec2 backPos = glm::vec2(nChunk.data.chunkPosition) - glm::vec2(0.0, chunkBounds);

			int rightInd = findChunkWithPos(glm::vec3(rightPos.x, 0.0, rightPos.y));
			int leftInd = findChunkWithPos(glm::vec3(leftPos.x, 0.0, leftPos.y));

			int frontInd = findChunkWithPos(glm::vec3(frontPos.x, 0.0, frontPos.y));
			int backInd = findChunkWithPos(glm::vec3(backPos.x, 0.0, backPos.y));
			*/

			/**/
			glm::vec3 rightPos = glm::vec3(nChunk.data.chunkPosition) + glm::vec3(chunkBounds, 0.0, 0.0);
			glm::vec3 leftPos = glm::vec3(nChunk.data.chunkPosition) - glm::vec3(chunkBounds, 0.0, 0.0);

			glm::vec3 frontPos = glm::vec3(nChunk.data.chunkPosition) + glm::vec3(0.0, 0.0, chunkBounds);
			glm::vec3 backPos = glm::vec3(nChunk.data.chunkPosition) - glm::vec3(0.0, 0.0, chunkBounds);

			int rightInd = findChunkWithPos(rightPos);
			int leftInd = findChunkWithPos(leftPos);

			int frontInd = findChunkWithPos(frontPos);
			int backInd = findChunkWithPos(backPos);
			
			glm::vec3 upPos = glm::vec3(chunks[i].data.chunkPosition) + glm::vec3(0.0, chunkBounds, 0.0);
			glm::vec3 downPos = glm::vec3(chunks[i].data.chunkPosition) - glm::vec3(0.0, chunkBounds, 0.0);
			int upInd = findChunkWithPos(upPos);
			int downInd = findChunkWithPos(downPos);

			if (upInd < 0 || !chunks[upInd].data.generated) {// if we found a non generated chunk in that position
				for (int x = 0; x < chunks.size(); x++) {
					if (chunks[x].data.generated) continue;

					chunks[x].deleteChunkData();
					chunks[x].generateChunk(upPos, seed);
					chunks[x].generateMesh();

					//chunkMap.insert_or_assign(upPos, x);
					break; // we found a non generated chunk, we can break and generate it
				}
			}

			if (downInd < 0 || !chunks[downInd].data.generated) {// if we found a non generated chunk in that position
				for (int x = 0; x < chunks.size(); x++) {
					if (chunks[x].data.generated) continue;

					chunks[x].deleteChunkData();
					chunks[x].generateChunk(downPos, seed);
					chunks[x].generateMesh();

					//chunkMap.insert_or_assign(downPos, x);
					break; // we found a non generated chunk, we can break and generate it
				}
			}


			// in the inside of these, we need to loop thru and find the next chunk that is not generated, and generate it, if we find a chunk that is generated, we can just continue

			if (rightInd < 0 || !chunks[rightInd].data.generated) {// if we found a non generated chunk in that position
				for (int x = 0; x < chunks.size(); x++) {
					if (chunks[x].data.generated) continue;

					chunks[x].deleteChunkData();
					chunks[x].generateChunk(rightPos, seed);
					chunks[x].generateMesh();

					//chunkMap.insert_or_assign(rightPos, x);
					break; // we found a non generated chunk, we can break and generate it
				}
			}

			if (leftInd < 0 || !chunks[leftInd].data.generated) {// if we found a non generated chunk in that position
				for (int x = 0; x < chunks.size(); x++) {
					if (chunks[x].data.generated) continue;

					chunks[x].deleteChunkData();
					chunks[x].generateChunk(leftPos, seed);
					chunks[x].generateMesh();

					//chunkMap.insert_or_assign(leftPos, x);
					break; // we found a non generated chunk, we can break and generate it
				}
			}

			if (frontInd < 0 || !chunks[frontInd].data.generated) {// if we found a non generated chunk in that position
				for (int x = 0; x < chunks.size(); x++) {
					if (chunks[x].data.generated) continue;

					chunks[x].deleteChunkData();
					chunks[x].generateChunk(frontPos, seed);
					chunks[x].generateMesh();

					//chunkMap.insert_or_assign(frontPos, x);

					break; // we found a non generated chunk, we can break and generate it
				}
			}

			if (backInd < 0 || !chunks[backInd].data.generated) {// if we found a non generated chunk in that position
				for (int x = 0; x < chunks.size(); x++) {
					if (chunks[x].data.generated) continue;

					chunks[x].deleteChunkData();
					chunks[x].generateChunk(backPos, seed);
					chunks[x].generateMesh();

					//chunkMap.insert_or_assign(backPos, x);

					break; // we found a non generated chunk, we can break and generate it
				}
			}


		}
		// push chunk at player position
		if (!anyAlreadyGenerated) {
			chunks[0].deleteChunkData();
			//chunks[0].generateChunk(glm::vec3(playerChunkPos.x, 0.0, playerChunkPos.y), seed);
			chunks[0].generateChunk(playerChunkPos, seed);
			chunks[0].generateMesh();

			//chunkMap.insert_or_assign(playerChunkPos, 0);
		}


		//uploadChunkQueue();
	}

	void vxWorld::uploadChunkQueue(){
		//std::lock_guard<std::mutex> lock(chunkMutex);

		for (auto& nChunk : chunks) {
			if (!nChunk.data.meshReady || !nChunk.data.generated) continue; // skip if not generated
			// upload the mesh + clear the existing buffers, this is to prevent memory leaks, as we are generating a new mesh, we need to delete the old one
			nChunk.deleteBuffers();
			nChunk.uploadMesh();
		}

	}

}