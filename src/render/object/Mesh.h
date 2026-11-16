#pragma once

#include <core/swGL.h>

#include <render/shader/shader.h>

#include "Render/Buffer/VAO.h"
#include "Render/Buffer/EBO.h"
#include <render/object/texture2D.h>

#include <string>
#include <iostream>
#include <memory>
#include <vector>

namespace sage {

	class Mesh {
	private:

	public:

		uint64_t meshUUID;

		struct Builder {
			std::vector<Vertex> vertices;
			std::vector<GLuint> indices;
			std::vector<Texture2D*> textures;
		};

		Builder builder;

		Mesh(Builder& builder);
		~Mesh();

		Mesh(const Mesh&) = delete;
		Mesh& operator=(const Mesh&) = delete;

		void bindMaterial(Shader& shader);
		void draw();

		std::string name = "empty";
		bool culled = false; // reset on end of draw;
		bool HasBones = false;

		float emissionPower = 0.0f;

	private:

		void create(Builder& builder);
		void setupMesh();
		void Delete();

		VAO VAO;
		VBO nVBO;
		EBO nEBO;
	};
}