#include "SSBO.h"

namespace sage {
	void SSBO::create(GLenum drawflag, const void* data, size_t size, GLint slot){
		this->slot = slot;
		this->drawflag = drawflag;
		glGenBuffers(1, &ID);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, ID);
		glBufferData(GL_SHADER_STORAGE_BUFFER, size, data, drawflag); // 1024, NULL, GL_DYNAMIC_DRAW
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, slot, ID); // 6
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0); // Unbind
	}

	void SSBO::update(const void* data, size_t size){
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, ID);
		glBufferData(GL_SHADER_STORAGE_BUFFER, size, data, drawflag); // MDFS.size() * sizeof(MDF), MDFS.data(), GL_DYNAMIC_DRAW
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, slot, ID);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
	}

	void SSBO::Delete(){
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
		glDeleteBuffers(1, &ID);

		ID = 0;
		slot = 0;
		drawflag = GL_DYNAMIC_DRAW;
	}
}