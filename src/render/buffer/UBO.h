#pragma once

#include<glm/glm.hpp>
#include <core/swGL.h>
#include <GLFW/glfw3.h>

namespace sage {

	class UBO{
	public:
		void create(GLenum drawflag, size_t size);
		void update(const void* data, size_t size);
		void bind(GLuint binding);

		GLuint fetchId() const { return ID; };
	
		void Delete();

	private:
		GLuint ID = 0;
	};

}