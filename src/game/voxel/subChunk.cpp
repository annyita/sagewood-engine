#include "subChunk.h"

#define STB_PERLIN_IMPLEMENTATION
#include <stb/stb_perlin.h>

#include <util/swMath.h>

#include <render/renderUtils/debugCube.h>
#include <util/transform.h>

namespace sage {

	SubChunk::SubChunk() {
	}

	SubChunk::~SubChunk() {
		deleteMesh();
		data.blocks.clear();
	}

	void SubChunk::create(int chunkArea, int chunkBounds) {
		data.chunkArea = chunkArea;
		data.chunkBounds = chunkBounds;
	}

	void SubChunk::generateChunk(glm::ivec3 position, uint64_t seed){
		data.blocks.clear();
		data.blocks.reserve(data.chunkArea * data.chunkArea * data.chunkArea);
		data.chunkPosition = position;
		data.seed;

		int halfChunkArea = data.chunkArea / 2;

		//float frequency = 0.05f;
		float frequency = 0.1f;

		float surfaceFrequency = 0.009f;
		int surface = 60;
		int caveLevel = -30;
		int snowLevel = 60;

		float blockScale = 1.0 / static_cast<float>(data.chunkArea / data.chunkBounds);

		for (int x = -halfChunkArea; x < halfChunkArea; x++)
			for (int y = -halfChunkArea; y < halfChunkArea; y++)
				for (int z = -halfChunkArea; z < halfChunkArea; z++) {

					float globalX = position.x + x * blockScale;
					float globalY = position.y + y * blockScale;
					float globalZ = position.z + z * blockScale;

					float snx = (globalX * surfaceFrequency);// +(float(seed) * 480.048f);
					float snz = (globalZ * surfaceFrequency);// +(float(seed) * 125.234f);

					float surfaceNoise = stb_perlin_noise3_seed(snx, 0.0, snz, 0, 0, 0, seed) * 0.5f +
						stb_perlin_noise3_seed(snx * 2.0, 0.0, snz * 2.0, 0, 0, 0, seed) * 0.25f;

					float height = surface + (surfaceNoise * 40.0f);

					float distFromSurface = glm::distance(globalY, height);

					// thanks calcsoup website for the random numbers
					float nx = (globalX * frequency);
					float ny = (globalY * frequency);
					float nz = (globalZ * frequency);

					float density = stb_perlin_noise3_seed(nx, ny, nz, 0, 0, 0, seed);
					//float density = 0.0;

					//density *= 100.0;

					Block::blockData bd;

					bd.blockID = Block::dirt;

					if (globalY - 5 > height) density = 1.0;
					if (globalY < height) density *= glm::max(distFromSurface, 0.3f);

					density = (density + 1.0f) * 0.5f;


					if (density > 0.55) {
						bd.blockID = Block::air;
					}

					data.blocks.push_back(bd);
				}

		/**/

		for (size_t i = 0; i < data.blocks.size(); i++) {
			if (data.blocks[i].blockID == Block::air) continue; // skip if air (would be nice if we could map air to translucents)

			glm::ivec3 flocation = getLocationFromChunkIndex(i, data.chunkArea);
			int topInd = getIndexFromChunkLocation(flocation.x, flocation.y + 1, flocation.z, data.chunkArea);

			if (topInd < 0) continue;


			// a switch would be better here but its fine
			if (isAir(topInd) && (position.y + flocation.y) > caveLevel) {
				data.blocks[i].blockID = Block::grass;

				if ((position.y + flocation.y) > snowLevel)
					data.blocks[i].blockID = Block::snow;
			}
			else {
				data.blocks[i].blockID = Block::stone;
			}
		}


		for (size_t i = 0; i < data.blocks.size(); i++) {

			bool isAir = false;
			if (data.blocks[i].blockID == Block::air) isAir = true; // skip if air (would be nice if we could map air to translucents)

			glm::ivec3 flocation = getLocationFromChunkIndex(i, data.chunkArea);
			// a switch would be better here but its fine


			int topInd = getIndexFromChunkLocation(flocation.x, flocation.y + 1, flocation.z, data.chunkArea);
			if (topInd >= 0 && isBlock(Block::grass, topInd) && !isAir) {
				data.blocks[i].blockID = Block::dirt;
			}
			int bottomInd = getIndexFromChunkLocation(flocation.x, flocation.y - 1, flocation.z, data.chunkArea);
			if (bottomInd >= 0 && isBlock(Block::grass, bottomInd) && isAir && swMath::hash14(glm::vec4(flocation.x, flocation.y, flocation.z, seed)) < 0.35) {
				data.blocks[i].blockID = Block::shortgrass;
			}

		}

		
		data.generated = true;
	}

	void SubChunk::generateMesh() {
		vertices.clear();
		indices.clear();

		// mesher, probably would go better not here but its fine for now

		for (int i = 0; i < data.blocks.size(); i++) {
			if (data.blocks[i].blockID == Block::air) continue; // skip if air (would be nice if we could map air to translucents)

			glm::ivec3 location = getLocationFromChunkIndex(i, data.chunkArea);

			if (data.blocks[i].blockID == Block::shortgrass) {
				glm::vec2 offset = (glm::fract(swMath::hash23(glm::vec3(location) + static_cast<float>(data.seed))) - 0.5f) * 0.4f;
				insertCross(glm::vec3(location) + glm::vec3(0.5 + offset.x, 0.5, 0.5 + offset.y), getBlockMaterialID(Block::shortgrass, 0));
				continue;
			}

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

			if (topInd < 0 || isTransparent(topInd)) {
				insertFace(
					glm::vec3(location.x,	     location.y + 1.0f, location.z + 1.0f),
					glm::vec3(location.x + 1.0f, location.y + 1.0f, location.z + 1.0f),
					glm::vec3(location.x + 1.0f, location.y + 1.0f, location.z),
					glm::vec3(location.x,		 location.y + 1.0f, location.z),
					glm::vec2(0.0f, 0.0f),
					glm::vec2(1.0f, 0.0f),
					glm::vec2(1.0f, 1.0f),
					glm::vec2(0.0f, 1.0f),
					0, getBlockMaterialID(data.blocks[i].blockID, 0)//, fetchLightLvl(topInd)
				);
			}
			if (bottomInd < 0 || isTransparent(bottomInd)) {
				insertFace(
					glm::vec3(location.x,		 location.y, location.z),
					glm::vec3(location.x + 1.0f, location.y, location.z),
					glm::vec3(location.x + 1.0f, location.y, location.z + 1.0f),
					glm::vec3(location.x,		 location.y, location.z + 1.0f),
					glm::vec2(0.0f, 0.0f),
					glm::vec2(1.0f, 0.0f),
					glm::vec2(1.0f, 1.0f),
					glm::vec2(0.0f, 1.0f),
					1, getBlockMaterialID(data.blocks[i].blockID, 1)//, fetchLightLvl(bottomInd)
				);
			}

			if (rightInd < 0 || isTransparent(rightInd)) {
				insertFace(
					glm::vec3(location.x + 1.0f, location.y,		location.z + 1.0f),
					glm::vec3(location.x + 1.0f, location.y,		location.z),
					glm::vec3(location.x + 1.0f, location.y + 1.0f, location.z),
					glm::vec3(location.x + 1.0f, location.y + 1.0f, location.z + 1.0f),
					glm::vec2(0.0f, 0.0f),
					glm::vec2(1.0f, 0.0f),
					glm::vec2(1.0f, 1.0f),
					glm::vec2(0.0f, 1.0f),
					2, getBlockMaterialID(data.blocks[i].blockID, 2)//, fetchLightLvl(rightInd)
				);
			}
			if (leftInd < 0 || isTransparent(leftInd)) {
				insertFace(
					glm::vec3(location.x, location.y,		 location.z),
					glm::vec3(location.x, location.y,		 location.z + 1.0f),
					glm::vec3(location.x, location.y + 1.0f, location.z + 1.0f),
					glm::vec3(location.x, location.y + 1.0f, location.z),
					glm::vec2(0.0f, 0.0f),
					glm::vec2(1.0f, 0.0f),
					glm::vec2(1.0f, 1.0f),
					glm::vec2(0.0f, 1.0f),
					3, getBlockMaterialID(data.blocks[i].blockID, 3)//, fetchLightLvl(leftInd)
				);
			}

			if (frontInd < 0 || isTransparent(frontInd)) {
				insertFace(
					glm::vec3(location.x,		 location.y,		location.z + 1.0f),
					glm::vec3(location.x + 1.0f, location.y,		location.z + 1.0f),
					glm::vec3(location.x + 1.0f, location.y + 1.0f, location.z + 1.0f),
					glm::vec3(location.x,	     location.y + 1.0f, location.z + 1.0f),
					glm::vec2(0.0f, 0.0f),
					glm::vec2(1.0f, 0.0f),
					glm::vec2(1.0f, 1.0f),
					glm::vec2(0.0f, 1.0f),
					4, getBlockMaterialID(data.blocks[i].blockID, 4)//, fetchLightLvl(frontInd)
				);
			}
			if (backInd < 0 || isTransparent(backInd)) {
				insertFace(
					glm::vec3(location.x + 1.0f,	location.y,			location.z),
					glm::vec3(location.x,			location.y,			location.z),
					glm::vec3(location.x,			location.y + 1.0f, location.z),
					glm::vec3(location.x + 1.0f,	location.y + 1.0f, location.z),
					glm::vec2(0.0f, 0.0f),
					glm::vec2(1.0f, 0.0f),
					glm::vec2(1.0f, 1.0f),
					glm::vec2(0.0f, 1.0f),
					5, getBlockMaterialID(data.blocks[i].blockID, 5)//, fetchLightLvl(backInd)
				);
			}

		}

		// maintain the same area of a 16 cubic minecraft chunk
		//float blockScale = 1.0 / static_cast<float>(data.chunkArea) / static_cast<float>(data.chunkBounds);
		float blockScale = 1.0 / static_cast<float>(data.chunkArea / data.chunkBounds);
		for (auto& verts : vertices) verts.position *= blockScale; // scale down

		data.meshReady = true;
	}

	void SubChunk::uploadMesh() {
		VAO.Delete();
		nVBO.Delete();
		nEBO.Delete();

		// generate the buffers
		VAO.generateVAO();
		VAO.Bind();
		nVBO.generateVBO(vertices.data(), vertices.size() * sizeof(Block::blockVertex));
		nEBO.Bind();
		nEBO.generateEBO(indices);

		VAO.LinkAttrib(nVBO, 0, 3, GL_FLOAT, GL_FALSE, sizeof(Block::blockVertex), (void*)offsetof(Block::blockVertex, position));
		VAO.LinkAttrib(nVBO, 1, 2, GL_FLOAT, GL_FALSE, sizeof(Block::blockVertex), (void*)offsetof(Block::blockVertex, uv));
		VAO.LinkAttribI(nVBO, 2, 1, GL_UNSIGNED_BYTE, sizeof(Block::blockVertex), (void*)offsetof(Block::blockVertex, normalIndex));
		VAO.LinkAttribI(nVBO, 3, 1, GL_UNSIGNED_SHORT, sizeof(Block::blockVertex), (void*)offsetof(Block::blockVertex, materialID));
		//VAO.LinkAttribI(nVBO, 3, 1, GL_UNSIGNED_BYTE, sizeof(blockVertex), (void*)offsetof(blockVertex, shadow));

		VAO.Unbind();
		nVBO.Unbind();
		nEBO.Unbind();

		// set the mesh ready flag to false, so we know we dont need to upload it again, unless we delete the mesh and generate a new one
		data.meshReady = false;
	}

	void SubChunk::deleteBuffers(){
		VAO.Delete();
		nVBO.Delete();
		nEBO.Delete();
	}

	void SubChunk::deleteMeshDataOnly(){
		vertices.clear();
		indices.clear();

		//data.meshReady = false;
	}

	void SubChunk::deleteMesh() {
		deleteBuffers();
		deleteMeshDataOnly();
	}

	void SubChunk::deleteChunkData(){
		data.blocks.clear();
		data.generated = false;
	}

	void SubChunk::draw(Shader& shader) {

		//dbgCube::uploadDrawWireFrame(transform::trsToTransformMatrix(data.chunkPosition, glm::vec3(0.0), glm::vec3(data.chunkBounds)));

		if (vertices.empty() || indices.empty()) return;

		shader.setVec3(0, data.chunkPosition);

		VAO.Bind();

		nEBO.Bind();

		glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);

		VAO.Unbind();
	}

	int SubChunk::getBlockMaterialID(Block::block nBlock, int nomalIndex){
		switch (nBlock) {
		case Block::dirt:
			return 1;
			break;
		case Block::grass:
			if (nomalIndex == 0) return 3; // top
			if (nomalIndex == 1) return 1; // bottom

			return 2; // side
			break;
		case Block::stone:
			return 4;
			break;
		case Block::snow:
			return 5;
			break;
		case Block::shortgrass:
			return 6;
			break;
		default:
			return 0;
			break;
		}

		return 0;
	}

	// 6, 7, 8, 9 will be the new normal indexes for diagonals
	void SubChunk::insertCross(glm::vec3 p, uint16_t materialID){

		/**/
		insertFace(
			p + (glm::vec3(-0.707107, -1.0, -0.707107) * glm::vec3(0.5)),
			p + (glm::vec3( 0.707107, -1.0,  0.707107) * glm::vec3(0.5)), 
			p + (glm::vec3(0.707107, 1.0, 0.707107) * glm::vec3(0.5)),
			p + (glm::vec3(-0.707107, 1.0, -0.707107) * glm::vec3(0.5)),
			glm::vec2(0.0f, 0.0f),
			glm::vec2(1.0f, 0.0f),
			glm::vec2(1.0f, 1.0f),
			glm::vec2(0.0f, 1.0f),
			6, materialID);

		insertFace(
			p + (glm::vec3( 0.707107, -1.0, -0.707107) * glm::vec3(0.5)),
			p + (glm::vec3(-0.707107, -1.0,  0.707107) * glm::vec3(0.5)),
			p + (glm::vec3(-0.707107, 1.0, 0.707107) * glm::vec3(0.5)),
			p + (glm::vec3(0.707107, 1.0, -0.707107) * glm::vec3(0.5)),
			glm::vec2(0.0f, 0.0f),
			glm::vec2(1.0f, 0.0f),
			glm::vec2(1.0f, 1.0f),
			glm::vec2(0.0f, 1.0f),
			7, materialID);

		

		// oppisite winding
		insertFace(
			p + (glm::vec3( 0.707107, -1.0,  0.707107) * glm::vec3(0.5)),
			p + (glm::vec3(-0.707107, -1.0, -0.707107) * glm::vec3(0.5)),
			p + (glm::vec3(-0.707107,  1.0, -0.707107) * glm::vec3(0.5)), 
			p + (glm::vec3( 0.707107,  1.0,  0.707107) * glm::vec3(0.5)),
			glm::vec2(0.0f, 0.0f),
			glm::vec2(1.0f, 0.0f),
			glm::vec2(1.0f, 1.0f),
			glm::vec2(0.0f, 1.0f),
			8, materialID);

		insertFace(
			p + (glm::vec3(-0.707107, -1.0,  0.707107) * glm::vec3(0.5)),
			p + (glm::vec3( 0.707107, -1.0, -0.707107) * glm::vec3(0.5)),
			p + (glm::vec3( 0.707107,  1.0, -0.707107) * glm::vec3(0.5)),
			p + (glm::vec3(-0.707107,  1.0,  0.707107) * glm::vec3(0.5)),
			glm::vec2(0.0f, 0.0f),
			glm::vec2(1.0f, 0.0f),
			glm::vec2(1.0f, 1.0f),
			glm::vec2(0.0f, 1.0f),
			9, materialID);

	}

	void SubChunk::insertFace(glm::vec3 p0, glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, glm::vec2 uv0, glm::vec2 uv1, glm::vec2 uv2, glm::vec2 uv3, uint8_t normalIndex, uint16_t materialID) { // , uint8_t shadow
		GLuint currentIndex = static_cast<GLuint>(vertices.size());

		// dummy value
		glm::vec4 colour = glm::vec4(1.0);

		vertices.push_back({ p0, uv0, normalIndex, materialID }); // , glm::vec2(0.0f, 0.0f)
		vertices.push_back({ p1, uv1, normalIndex, materialID }); // , glm::vec2(1.0f, 0.0f) 
		vertices.push_back({ p2, uv2, normalIndex, materialID }); // , glm::vec2(1.0f, 1.0f)
		vertices.push_back({ p3, uv3, normalIndex, materialID }); // , glm::vec2(0.0f, 1.0f)

		indices.push_back(currentIndex + 0);
		indices.push_back(currentIndex + 1);
		indices.push_back(currentIndex + 2);

		indices.push_back(currentIndex + 2);
		indices.push_back(currentIndex + 3);
		indices.push_back(currentIndex + 0);

	}
}