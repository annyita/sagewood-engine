#pragma once
#include <core/swGL.h>

namespace sage {

	class RenderQuad {
	public:

		static void init();

		static void draw();

		static void Delete();

	private:
		static unsigned int VAO, VBO, EBO;
	};
}