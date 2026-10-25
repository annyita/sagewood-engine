#include "UBO.h"

namespace sage {
	void UBO::create(GLenum drawflag, size_t size){
		glGenBuffers(1, &ID);
		glBindBuffer(GL_UNIFORM_BUFFER, ID);

		glBufferData(GL_UNIFORM_BUFFER, size, nullptr, GL_DYNAMIC_DRAW); // GL_DYNAMIC_DRAW, GL_STATIC_DRAW
		glBindBuffer(GL_UNIFORM_BUFFER, 0);
	}

	void UBO::update(const void* data, size_t size){
		glBindBuffer(GL_UNIFORM_BUFFER, ID);
		glBufferSubData(GL_UNIFORM_BUFFER, 0, size, data);
		glBindBuffer(GL_UNIFORM_BUFFER, 0);
	}
	void UBO::bind(GLuint binding){
		glBindBufferBase(GL_UNIFORM_BUFFER, binding, ID);
	}
	void UBO::Delete(){
		if (ID != 0) {
			glDeleteBuffers(1, &ID);
			ID = 0;
		}
	}
}