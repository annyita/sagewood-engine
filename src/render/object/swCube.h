#pragma once{

#include <core/swGL.h>

#include "Render/Buffer/VAO.h"
#include "Render/Buffer/EBO.h"

namespace sage {

	class Cube{
	public:

		struct uvARG {
			glm::vec2 max = glm::vec2(1.0f, 1.0f);
			glm::vec2 min = glm::vec2(0.0f, 0.0f);
		};

		struct cubeArgument {
			glm::vec3 position = glm::vec3(0.0); // should only really be used as an offset
			glm::vec3 extents  = glm::vec3(1.0);
			uvARG frontUV;
			uvARG backUV;
			uvARG leftUV;
			uvARG rightUV;
			uvARG bottomUV;
			uvARG topUV;
		};

		Cube();
		Cube(cubeArgument argument);
		~Cube();

		Cube(const Cube&) = delete;
		Cube& operator=(const Cube&) = delete;

		void draw();

		void init();
		void Delete();

	private:
		cubeArgument argument;

		VAO nVAO;
		VBO nVBO;
		EBO nEBO;
	};
}