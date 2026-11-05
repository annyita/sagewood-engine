#pragma once

#include <glm/glm.hpp>

#include <vector>

#include <render/object/Mesh.h>

#include "Render/Buffer/VAO.h"
#include "Render/Buffer/EBO.h"

#include <physics/collision.h>

#include <render/shader/Shader.h>

namespace sage {

	// puto utside class
	enum block {
		air = 0,
		dirt = 1,
		grass = 2,
		stone = 3,
		snow = 4
	};

	class chunk{
	public:
		
		struct blockData {
			block blockID;
			float lightlevel = 1.0f;
		};

		struct chunkData {
			std::vector<blockData> blocks;
			int chunkArea = 16;
			int chunkBounds = 16;
			bool meshReady = false;
			bool generated = false;
			glm::ivec3 chunkPosition = glm::ivec3(0);
		};
		chunkData data;

		struct blockVertex {
			glm::vec3 position; // 8
			uint8_t normalIndex; // 1
			uint16_t materialID; // 2
			//uint8_t shadow; // 1
		};

		chunk();
		~chunk();

		chunk(const chunk&) = delete;
		chunk& operator=(const chunk&) = delete;

		void generateChunk(glm::ivec3 position, uint64_t seed, int chunkArea, int chunkBounds);
		void generateMesh();

		// upload/remove to and from vbo
		void uploadMesh();
		void deleteBuffers();
		void deleteMeshDataOnly();
		void deleteMesh();
		void deleteChunkData();

		void draw(Shader& shader);

		static int getBlockMaterialID(block nBlock, int nomalIndex);

		// will make public for now

		static int getIndexFromChunkLocation(int x, int y, int z, int area) {
			int halfArea = area / 2;

			if (x < -halfArea || x >= halfArea ||
				y < -halfArea || y >= halfArea ||
				z < -halfArea || z >= halfArea )
				return -1;

			int ux = x + halfArea;
			int uy = y + halfArea;
			int uz = z + halfArea;

			return (ux * area * area) + (uy * area) + uz;

			//return x * (area * area) + y * area + z;
			//return x + area * (y + area * z);
		}

		static glm::ivec3 getLocationFromChunkIndex(int index, int area) {

			int halfArea = area / 2;

			int ux = index / (area * area);  // x
			int uy = (index / area) % area;  // y
			int uz = index % area;			// z

			return glm::ivec3(
				ux - halfArea,
				uy - halfArea,
				uz - halfArea
			);
		}

		bool isAir(int index) const {
			if (index < 0 || index >= (int)data.blocks.size()) return true;

			if (data.blocks[index].blockID == block::air) return true;
			return false;
		}

		bool isBlock(block nBlock, int index) const {
			if (index < 0 || index >= (int)data.blocks.size()) return false;

			if (data.blocks[index].blockID == nBlock) return true;
			return false;
		}

		void setBlock(block nBlock, glm::ivec3 p, int area) const {
			int index = getIndexFromChunkLocation(p.x, p.y, p.z, area);

			data.blocks[index].blockID == nBlock;
		}

		void setBlock(block nBlock, int index) const {
			data.blocks[index].blockID == nBlock;
		}

		int fetchLightLvl(int index) const {
			if (index < 0 || index >= (int)data.blocks.size()) return 0; // push default value
			return data.blocks[index].lightlevel;
		}

	private:

		std::vector<blockVertex> vertices;
		std::vector<GLuint> indices;

		VAO VAO;
		VBO nVBO;
		EBO nEBO;

		void insertFace(glm::vec3 p0, glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, uint8_t normalIndex, uint16_t materialID); //  uint8_t shadow

		static constexpr glm::vec3 normals[6] = {
		glm::vec3( 0.0f,  1.0f,  0.0f), // up
		glm::vec3( 0.0f, -1.0f,  0.0f), // down
		glm::vec3( 1.0f,  0.0f,  0.0f), // right
		glm::vec3(-1.0f,  0.0f,  0.0f), // left
		glm::vec3( 0.0f,  0.0f,  1.0f), // front
		glm::vec3( 0.0f,  0.0f, -1.0f)  // back
		};

	};
}