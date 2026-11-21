#pragma once

#include <map>
#include <unordered_map>
#include <vector>
#include <string>
#include <render/object/Model.h>
#include <render/shader/Shader.h>

namespace sage {

	class modelManager {
	public:

		struct modelObject {
			Model* model;
			std::string path;
			uint64_t handle;
			int referenceCount = 0;
		};

		static std::vector<modelObject> models;

		static uint64_t fetchHandle(std::string path);
		static int fetchIndex(uint64_t UUID); // for loop for now
		static bool isIndexValid(int index) {
			if (index < 0 || index >= (int)models.size()) return false;

			return true;
		};


		// checks if index at uuid is still valid, if not update index and return false
		static bool validateIndexID(int& index, uint64_t uuid);
		static void draw(Shader& shader, glm::mat4 global, int index);
		static void draw(Shader& shader, glm::mat4 global, glm::mat4 prevGlobal, int index);

		static uint64_t create(std::string path);

		static void remove(uint64_t uuid);
		static void remove(int index);

	private:

		// path to handle map
		static std::unordered_map<std::string, uint64_t> handleMap;

	};

}