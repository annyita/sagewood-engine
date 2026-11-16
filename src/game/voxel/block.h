#pragma once

#include <glm/glm.hpp>

namespace sage {

	class Block{

	public:
		
		enum block {
			air = 0,
			dirt = 1,
			grass = 2,
			stone = 3,
			snow = 4,
			shortgrass = 5
		};

		struct blockData {
			block blockID;
			float lightlevel = 1.0f;
		};

		struct blockVertex {
			glm::vec3 position; // 8/12
			glm::vec2 uv; // 8 
			uint8_t normalIndex; // 1 uint8_t
			uint16_t materialID; // 2 uint16_t
			//uint8_t shadow; // 1
		};

		static bool isTransparent(block nBlock) {

			switch (nBlock){
			case sage::Block::air:
				return true;
				break;
			case sage::Block::shortgrass:
				return true;
				break;
			default:
				break;
			}

			return false;
		}

	private:

	};
}