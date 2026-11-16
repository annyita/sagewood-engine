#pragma once
#include <core/swGL.h>
#include"VBO.h"

class VAO
{
public:
	GLuint ID = 0;

	void generateVAO();
	void LinkAttribI(VBO& VBO, GLuint layout, GLuint numComponents, GLenum type, GLsizeiptr stride, void* offset);
	void LinkAttrib(VBO& VBO, GLuint layout, GLuint numComponents, GLenum type, GLenum normalized, GLsizeiptr stride, void* offset);
	void Bind();
	void Unbind();
	void Delete();
};