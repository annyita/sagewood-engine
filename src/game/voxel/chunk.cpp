#include "chunk.h"

#define STB_PERLIN_IMPLEMENTATION
#include <stb/stb_perlin.h>

namespace sage {

	chunk::chunk() {
	}

	chunk::~chunk() {
		deleteMesh();
		data.blocks.clear();
	}

	void chunk::generateChunk(glm::ivec3 position, uint64_t seed, int chunkArea, int chunkBounds){
		data.blocks.clear();
		data.blocks.reserve(chunkArea * chunkArea * chunkArea);

		data.chunkArea = chunkArea;
		data.chunkBounds = chunkBounds;
		data.chunkPosition = position;

		int halfChunkArea = chunkArea / 2;

		//float frequency = 0.05f;
		float frequency = 0.05f;
		float openingFactor = 0.1;

		float surfaceFrequency = 0.005f;
		int surface = 60;
		int caveLevel = -90;
		int snowLevel = 0;

		for (int x = -halfChunkArea; x < halfChunkArea; x++)
			for (int y = -halfChunkArea; y < halfChunkArea; y++)
				for (int z = -halfChunkArea; z < halfChunkArea; z++) {

					float globalX = position.x + x;
					float globalY = position.y + y;
					float globalZ = position.z + z;

					float snx = (globalX * surfaceFrequency);// +(float(seed) * 480.048f);
					float snz = (globalZ * surfaceFrequency);// +(float(seed) * 125.234f);

					float height = surface * stb_perlin_noise3_seed(snx, surface, snz, 0, 0, 0, seed);

					float distFromSurface = glm::distance(globalY, height);

					//frequency *= glm::clamp(distFromSurface * openingFactor, frequency, 0.5f);

					// thanks calcsoup website for the random numbers
					float nx = (globalX * frequency);
					float ny = (globalY * frequency);
					float nz = (globalZ * frequency);

					float density = stb_perlin_noise3_seed(nx, ny, nz, 0, 0, 0, seed);

					if (globalY > height) density = 0.0;

					if (globalY < height) density *= glm::max(distFromSurface, 0.3f);

					//stb_perlin_fbm_noise3

					density = (density + 1.0f) * 0.5f;

					blockData bd;
					bd.blockID = dirt;


					if (density > 0.45) {
						bd.blockID = air;
					}

					data.blocks.push_back(bd);
				}


		for (size_t i = 0; i < data.blocks.size(); i++) {
			if (data.blocks[i].blockID == air) continue; // skip if air (would be nice if we could map air to translucents)

			glm::ivec3 flocation = getLocationFromChunkIndex(i, data.chunkArea);
			int topInd = getIndexFromChunkLocation(flocation.x, flocation.y + 1, flocation.z, data.chunkArea);

			if (topInd < 0) continue;


			// a switch would be better here but its fine
			if (isAir(topInd) && (position.y + flocation.y) > caveLevel) {
				data.blocks[i].blockID = grass;

				if ((position.y + flocation.y) > snowLevel)
					data.blocks[i].blockID = snow;
			}
			else {
				data.blocks[i].blockID = stone;
			}
		}

		for (size_t i = 0; i < data.blocks.size(); i++) {
			if (data.blocks[i].blockID == air) continue; // skip if air (would be nice if we could map air to translucents)

			glm::ivec3 flocation = getLocationFromChunkIndex(i, data.chunkArea);
			int topInd = getIndexFromChunkLocation(flocation.x, flocation.y + 1, flocation.z, data.chunkArea);

			if (topInd < 0) continue;

			// a switch would be better here but its fine

			if (isBlock(grass, topInd)) {
				data.blocks[i].blockID = dirt;
			}

		}
		data.generated = true;
	}

	void chunk::generateMesh() {
		vertices.clear();
		indices.clear();

		// mesher, probably would go better not here but its fine for now

		for (int i = 0; i < data.blocks.size(); i++) {
			if (data.blocks[i].blockID == air) continue; // skip if air (would be nice if we could map air to translucents)

			glm::ivec3 location = getLocationFromChunkIndex(i, data.chunkArea);

			// check top to see if grass


			int topInd = getIndexFromChunkLocation(location.x, location.y + 1, location.z, data.chunkArea);
			int bottomInd = getIndexFromChunkLocation(location.x, location.y - 1, location.z, data.chunkArea);

			int rightInd = getIndexFromChunkLocation(location.x + 1, location.y, location.z, data.chunkArea);
			int leftInd = getIndexFromChunkLocation(location.x - 1, location.y, location.z, data.chunkArea);

			int frontInd = getIndexFromChunkLocation(location.x, location.y, location.z + 1, data.chunkArea);
			int backInd = getIndexFromChunkLocation(location.x, location.y, location.z - 1, data.chunkArea);

			//glm::ivec3 location = flocation;  + data.chunkPosition

			// just for now because its a lot of effort for testing, i will just cull blocks inside

			//data.chunkPosition

			// * glm::vec4(glm::vec3(dimness), 1.0);

			// gonna check if each index is lower than 0 and if so allow face for now

			if (topInd < 0 || isAir(topInd)) {
				insertFace(
					glm::vec3(location.x,	     location.y + 1.0f, location.z + 1.0f),
					glm::vec3(location.x + 1.0f, location.y + 1.0f, location.z + 1.0f),
					glm::vec3(location.x + 1.0f, location.y + 1.0f, location.z),
					glm::vec3(location.x,		 location.y + 1.0f, location.z),
					0, getBlockMaterialID(data.blocks[i].blockID, 0)//, fetchLightLvl(topInd)
				);
			}
			if (bottomInd < 0 || isAir(bottomInd)) {
				insertFace(
					glm::vec3(location.x,		 location.y, location.z),
					glm::vec3(location.x + 1.0f, location.y, location.z),
					glm::vec3(location.x + 1.0f, location.y, location.z + 1.0f),
					glm::vec3(location.x,		 location.y, location.z + 1.0f),
					1, getBlockMaterialID(data.blocks[i].blockID, 1)//, fetchLightLvl(bottomInd)
				);
			}

			if (rightInd < 0 || isAir(rightInd)) {
				insertFace(
					glm::vec3(location.x + 1.0f, location.y,		location.z + 1.0f),
					glm::vec3(location.x + 1.0f, location.y,		location.z),
					glm::vec3(location.x + 1.0f, location.y + 1.0f, location.z),
					glm::vec3(location.x + 1.0f, location.y + 1.0f, location.z + 1.0f),
					2, getBlockMaterialID(data.blocks[i].blockID, 2)//, fetchLightLvl(rightInd)
				);
			}
			if (leftInd < 0 || isAir(leftInd)) {
				insertFace(
					glm::vec3(location.x, location.y,		 location.z),
					glm::vec3(location.x, location.y,		 location.z + 1.0f),
					glm::vec3(location.x, location.y + 1.0f, location.z + 1.0f),
					glm::vec3(location.x, location.y + 1.0f, location.z),
					3, getBlockMaterialID(data.blocks[i].blockID, 3)//, fetchLightLvl(leftInd)
				);
			}

			if (frontInd < 0 || isAir(frontInd)) {
				insertFace(
					glm::vec3(location.x,		 location.y,		location.z + 1.0f),
					glm::vec3(location.x + 1.0f, location.y,		location.z + 1.0f),
					glm::vec3(location.x + 1.0f, location.y + 1.0f, location.z + 1.0f),
					glm::vec3(location.x,	     location.y + 1.0f, location.z + 1.0f),
					4, getBlockMaterialID(data.blocks[i].blockID, 4)//, fetchLightLvl(frontInd)
				);
			}
			if (backInd < 0 || isAir(backInd)) {
				insertFace(
					glm::vec3(location.x + 1.0f,	location.y,			location.z),
					glm::vec3(location.x,			location.y,			location.z),
					glm::vec3(location.x,			location.y + 1.0f, location.z),
					glm::vec3(location.x + 1.0f,	location.y + 1.0f, location.z),
					5, getBlockMaterialID(data.blocks[i].blockID, 5)//, fetchLightLvl(backInd)
				);
			}

		}

		// maintain the same area of a 16 cubic minecraft chunk
		//for (auto& verts : vertices) {
		//	verts.position *= 1.0 / (float(data.chunkArea) / data.chunkBounds); // scale down
		//}

		data.meshReady = true;
	}

	void chunk::uploadMesh() {
		// generate the buffers
		VAO.generateVAO();
		VAO.Bind();
		nVBO.generateVBO(vertices.data(), vertices.size() * sizeof(blockVertex));
		nEBO.Bind();
		nEBO.generateEBO(indices);

		VAO.LinkAttrib(nVBO, 0, 3, GL_FLOAT, GL_FALSE, sizeof(blockVertex), (void*)offsetof(blockVertex, position));
		VAO.LinkAttribI(nVBO, 1, 1, GL_UNSIGNED_BYTE, sizeof(blockVertex), (void*)offsetof(blockVertex, normalIndex));
		VAO.LinkAttribI(nVBO, 2, 1, GL_UNSIGNED_SHORT, sizeof(blockVertex), (void*)offsetof(blockVertex, materialID));
		//VAO.LinkAttribI(nVBO, 3, 1, GL_UNSIGNED_BYTE, sizeof(blockVertex), (void*)offsetof(blockVertex, shadow));

		VAO.Unbind();
		nVBO.Unbind();
		nEBO.Unbind();

		// set the mesh ready flag to false, so we know we dont need to upload it again, unless we delete the mesh and generate a new one
		data.meshReady = false;
	}

	void chunk::deleteBuffers(){
		VAO.Delete();
		nVBO.Delete();
		nEBO.Delete();
	}

	void chunk::deleteMeshDataOnly(){
		vertices.clear();
		indices.clear();

		//data.meshReady = false;
	}

	void chunk::deleteMesh() {
		deleteBuffers();
		deleteMeshDataOnly();
	}

	void chunk::deleteChunkData(){
		data.blocks.clear();
		data.generated = false;
	}

	void chunk::draw(Shader& shader) {
		if (vertices.empty() || indices.empty()) return;


		shader.setFloat3(0, data.chunkPosition);

		VAO.Bind();

		nEBO.Bind();

		glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);

		VAO.Unbind();
	}

	int chunk::getBlockMaterialID(block nBlock, int nomalIndex){
		switch (nBlock) {
		case sage::dirt:
			return 1;
			break;
		case sage::grass:
			if (nomalIndex == 0) return 3; // top
			if (nomalIndex == 1) return 1; // bottom

			return 2; // side
			break;
		case sage::stone:
			return 4;
			break;
		case sage::snow:
			return 5;
			break;
		default:
			return 0;
			break;
		}

		return 0;
	}

	void chunk::insertFace(glm::vec3 p0, glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, uint8_t normalIndex, uint16_t materialID) { // , uint8_t shadow
		GLuint currentIndex = static_cast<GLuint>(vertices.size());

		// dummy value
		glm::vec4 colour = glm::vec4(1.0);

		vertices.push_back({ p0, normalIndex, materialID }); // , glm::vec2(0.0f, 0.0f)
		vertices.push_back({ p1, normalIndex, materialID }); // , glm::vec2(1.0f, 0.0f) 
		vertices.push_back({ p2, normalIndex, materialID }); // , glm::vec2(1.0f, 1.0f)
		vertices.push_back({ p3, normalIndex, materialID }); // , glm::vec2(0.0f, 1.0f)

		indices.push_back(currentIndex + 0);
		indices.push_back(currentIndex + 1);
		indices.push_back(currentIndex + 2);

		indices.push_back(currentIndex + 2);
		indices.push_back(currentIndex + 3);
		indices.push_back(currentIndex + 0);
	}
}