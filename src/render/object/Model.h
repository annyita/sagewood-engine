#pragma once

#include <render/object/Mesh.h>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>

#include <cstdint>
#include <vector>
#include <memory>
#include <string>

#include <render/shader/Shader.h>
#include <render/object/texture2D.h>

namespace sage {

	class Model
	{
	public:
		Model(const char* file);
		~Model();

		Model(const Model&) = delete;
		Model& operator=(const Model&) = delete;

		void draw(Shader& shader, glm::mat4 global);
		void draw(Shader& shader, glm::mat4 global, glm::mat4 prevGlobal);

		uint64_t modelUUID;

		struct localTransformation {
			glm::vec3 localPosition = glm::vec3(0.0f);
			glm::quat localqRotation = glm::quat(0.0f, 0.0f, 0.0f, 0.0f);
			glm::vec3 localRotation = glm::vec3(0.0f);
			glm::vec3 localScale = glm::vec3(0.0f);
			glm::mat4 matrix = glm::mat4(1.0f);
		};

		std::vector<std::unique_ptr<Mesh>> meshes{};
		std::vector<localTransformation> localTransformations;

		std::vector<Texture2D*> textures;
		std::vector<Texture2D*> loadedTexture;
		std::vector<std::string> loadedTexPath;

	private:

		std::string path;
		std::string directory;

		void loadModel();
		void processNode(aiNode* node, const aiScene* scene);
		void processPositions(aiNode* node);

		std::unique_ptr<Mesh> processMesh(aiMesh* mesh, const aiScene* scene);

		std::vector<Vertex> assembleVertices(aiMesh* mesh);
		std::vector<GLuint> assembleIndices(aiMesh* mesh);
		std::vector<Texture2D*> assembleMaterials(aiMesh* mesh, const aiScene* scene);

		std::vector<Texture2D*> loadMaterialTextures(aiMaterial* mat, aiTextureType type,
			std::string typeName, int slot);

		int totalVertices = 0;
		int totalIndices = 0;
		int totalBones = 0;
	};
}