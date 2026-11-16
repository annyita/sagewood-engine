#pragma once
#include <core/swGL.h>
#include<vector>

class EBO
{
public:
	GLuint ID = 0;
	//EBO(std::vector<GLuint>& indices);
	void generateEBO(std::vector<GLuint>& indices);

	void Bind();
	void Unbind();
	void Delete();
};