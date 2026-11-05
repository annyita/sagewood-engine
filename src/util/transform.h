#pragma once

#include <glm/glm.hpp>

namespace sage {

	class transform
	{
	public:

		static glm::mat4 trsToTransformMatrix(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale);

		static glm::vec3 snapToGrid(const glm::vec3& pos, float gridSize) {
			return glm::round(pos / gridSize) * gridSize;
		}

	private:

	};
}