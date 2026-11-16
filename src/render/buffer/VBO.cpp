#include"VBO.h"

void VBO::generateVBO(const void* data, size_t size){
	glGenBuffers(1, &ID);
	glBindBuffer(GL_ARRAY_BUFFER, ID);
	glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}

void VBO::generateVBO(std::vector<Vertex>& vertices){
	glGenBuffers(1, &ID);
	glBindBuffer(GL_ARRAY_BUFFER, ID);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);
}

void VBO::generateVBO(std::vector<glm::mat4>& mat4s){
	glGenBuffers(1, &ID);
	glBindBuffer(GL_ARRAY_BUFFER, ID);
	glBufferData(GL_ARRAY_BUFFER, mat4s.size() * sizeof(glm::mat4), mat4s.data(), GL_STATIC_DRAW);
}

void VBO::Bind(){
	glBindBuffer(GL_ARRAY_BUFFER, ID);
}
void VBO::Unbind(){
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}
void VBO::Delete(){
	if (ID != 0) {
		glDeleteBuffers(1, &ID);
		ID = 0;
	}
}