#pragma once

#include <glm/glm.hpp>
#include <vector>
#include <memory>

#include <render/object/Mesh.h>
#include <render/object/Model.h>
#include <render/manager/lights.h>

namespace sage {

	class entityHandler {
	public:

		enum renderTypes {
			type_null = 0,
			type_model = 1
		};

		// core components
		struct transformation {
			glm::vec3 position = glm::vec3(0.0f);
			glm::vec3 rotation = glm::vec3(0.0f);
			glm::vec3 scale = glm::vec3(1.0f);

			glm::mat4 matrix = glm::mat4(1.0f);
			glm::mat4 lastMatrix = glm::mat4(1.0f);
		};

		struct rendering {
			bool doRender   = true;
			bool doCullFace = true;
			renderTypes renderType = type_null;

			// ID
			uint64_t renderid = -1;
			int renderIndex = 0;
		};
		// core componenets

		struct entity {
			std::string name = "NULL";
			transformation transform;
			rendering render;
			uint64_t uuid = -1;
		};

		std::vector<entity> entities;

		void create(entity&& entity);
		void remove(int index);

		uint64_t getUUID(int index) {
			return entities[index].uuid;
		};

		uint64_t getIndex(uint64_t uuid) {
			// i dont wanna do a map so this is fine for now
			for (size_t i = 0; i < entities.size(); i++) {
				if (uuid == getUUID(i)) return i;
			}

			return -1;
		}

		void transform(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale, int index);
		void transform(int index);
		void capturePriorTransforms();

		void destroy();

		int selectedEntity = 0;
		int selectedType = type_null;

	private:

	};

}