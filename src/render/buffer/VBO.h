#pragma once

#include<glm/glm.hpp>
#include <core/swGL.h>
#include<vector>

#define MAX_BONE_INFLUENCE 4

struct Vertex{
	glm::vec3 position;
	glm::vec3 normal;
	glm::vec3 colour;
	glm::vec2 uv;
	glm::vec3 tangent;
	glm::vec3 biTangent;
	int m_BoneIDs[MAX_BONE_INFLUENCE];
	float m_Weights[MAX_BONE_INFLUENCE];
};

class VBO
{
public:
	GLuint ID = 0;
	
	void generateVBO(const void* data, size_t size);
	void generateVBO(std::vector<Vertex>& vertices);
	void generateVBO(std::vector<glm::mat4>& mat4s);
	//VBO(std::vector<Vertex>& vertices);
	//VBO(std::vector<glm::mat4>& mat4s);

	void Bind();
	void Unbind();
	void Delete();
};