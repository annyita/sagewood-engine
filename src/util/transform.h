#pragma once

#include <glm/glm.hpp>

namespace sage {

	class transform
	{
	public:

		static glm::mat4 trsToTransformMatrix(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale);

	private:

	};
}