#pragma once

#include<glm/glm.hpp>
#include <core/swGL.h>
#include <GLFW/glfw3.h>

namespace sage {

	class SSBO{
	public:
		void create(GLenum drawflag, const void* data, size_t size, GLint slot);
		void update(const void* data, size_t size);

		GLuint fetchId() const { return ID; };
		GLint  fetchSlot() const { return slot;  };

		void Delete();

	private:
		GLuint ID = 0;
		GLint slot = 0;
		GLenum drawflag = GL_DYNAMIC_DRAW;
	};
}