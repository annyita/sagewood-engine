#include "Model.h"
#include <util/UUID.h>

#include <assimp/pbrmaterial.h>
#include <assimp/material.h>

#include <iostream>

#include <glm/glm.hpp>

#include <cstdlib>

#define debugPrint 1;

namespace sage {
	Model::Model(const char* file){
		this->modelUUID = UUID::returnHandle();
		path = file;
		loadModel();
	}
	
	Model::~Model(){
		localTransformations.clear();

		// dont need these with texture manager
		/**/
		for (size_t i = 0; i < textures.size(); i++){
			delete textures[i];
			textures[i] = nullptr;
		}
		for (size_t i = 0; i < loadedTexture.size(); i++) {
			delete loadedTexture[i];
			loadedTexture[i] = nullptr;
		}
		

		textures.clear();
		loadedTexture.clear();
		loadedTexPath.clear();
		meshes.clear();


	}
	void Model::draw(Shader& shader, glm::mat4 global){
		for (size_t i = 0; i < meshes.size(); i++){
			glm::mat4 modelMatrix = localTransformations[i].matrix * global;

			shader.setMat4("model", modelMatrix);
			shader.setMat3("normalMatrix", glm::transpose(glm::inverse(glm::mat3(modelMatrix))));

			meshes[i]->bindMaterial(shader);

			// i wanted to load isdoublesided from the model parser and have an override but i think its just cleaner
			// for now to have a flag for all outside of this

			meshes[i]->draw();
		}
	}

	void Model::draw(Shader& shader, glm::mat4 global, glm::mat4 prevGlobal){
		for (size_t i = 0; i < meshes.size(); i++) {
			glm::mat4 modelMatrix = localTransformations[i].matrix * global;
			glm::mat4 prevModelMatrix = localTransformations[i].matrix * prevGlobal;

			shader.setMat4("model", modelMatrix);
			shader.setMat4("prevModel", prevModelMatrix);
			shader.setMat3("normalMatrix", glm::transpose(glm::inverse(glm::mat3(modelMatrix))));

			meshes[i]->bindMaterial(shader);

			// i wanted to load isdoublesided from the model parser and have an override but i think its just cleaner
			// for now to have a flag for all outside of this

			meshes[i]->draw();
		}
	}
	
	void Model::loadModel(){
		Assimp::Importer import;

		const aiScene* scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_FlipUVs | aiProcess_CalcTangentSpace | aiProcess_JoinIdenticalVertices);

		if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
			std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
			return;
		}
		directory = path.substr(0, path.find_last_of('/'));

		#if debugPrint == 1
		std::cout << "loading Model: " << directory << std::endl;
		#endif

		processNode(scene->mRootNode, scene);
		
		#if debugPrint == 1
		std::system("cls"); // clear console
		#endif
	}
	void Model::processNode(aiNode* node, const aiScene* scene){
		// process all the node's meshes (if any)
		for (unsigned int i = 0; i < node->mNumMeshes; i++) {
			aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
			totalVertices += mesh->mNumVertices;
			totalIndices += mesh->mNumFaces * 3;
			totalBones += mesh->mNumBones;

			processPositions(node);
			meshes.push_back(processMesh(mesh, scene));
			//std::cout << meshes.size() << std::endl;
		}

		// then do the same for each of its children
		for (unsigned int i = 0; i < node->mNumChildren; i++) {
			processNode(node->mChildren[i], scene);
		}
	}
	void Model::processPositions(aiNode* node){
		aiMatrix4x4 localTransform = node->mTransformation;
		aiVector3D position; aiVector3D scale; aiQuaternion rotation;
		localTransform.Decompose(scale, rotation, position);

		glm::mat4 matrix = glm::mat4(1.0f);
		matrix = glm::translate(matrix, glm::vec3(position.x, position.y, position.z));
		glm::mat4 rotation_matrix = glm::mat4_cast(glm::quat(rotation.w, rotation.x, rotation.y, rotation.z));
		matrix = matrix * rotation_matrix;
		matrix = glm::scale(matrix, glm::vec3(scale.x, scale.y, scale.z));

		localTransformation newLocalTransformation;
		newLocalTransformation.localPosition = glm::vec3(position.x, position.y, position.z);
		newLocalTransformation.localScale = glm::vec3(scale.x, scale.y, scale.z);
		newLocalTransformation.localqRotation = glm::quat(rotation.w, rotation.x, rotation.y, rotation.z);
		glm::vec3 euler_radians = glm::eulerAngles(newLocalTransformation.localqRotation);
		newLocalTransformation.localRotation = glm::degrees(euler_radians);

		newLocalTransformation.matrix = matrix;

		localTransformations.push_back(newLocalTransformation);
	}

	std::unique_ptr<Mesh> Model::processMesh(aiMesh* mesh, const aiScene* scene) {

		Mesh::Builder newBuilder;

		newBuilder.vertices = assembleVertices(mesh);
		newBuilder.indices = assembleIndices(mesh);
		newBuilder.textures = assembleMaterials(mesh, scene);

		auto newMesh = std::make_unique<Mesh>(newBuilder);
		newMesh->name = mesh->mName.C_Str();




		return newMesh;
	}

	std::vector<Vertex> Model::assembleVertices(aiMesh* mesh){
		std::vector<Vertex> vertices;

		for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
			Vertex vertex;
			//SetVertexBoneDataToDefault(vertex); // feed dummy data

			// process vertex positions, normals and texture coordinates
			glm::vec3 vector;
			vector.x = mesh->mVertices[i].x;
			vector.y = mesh->mVertices[i].y;
			vector.z = mesh->mVertices[i].z;
			vertex.position = vector;

			vector.x = mesh->mNormals[i].x;
			vector.y = mesh->mNormals[i].y;
			vector.z = mesh->mNormals[i].z;
			vertex.normal = vector;

			vector.x = mesh->mTangents[i].x;
			vector.y = mesh->mTangents[i].y;
			vector.z = mesh->mTangents[i].z;
			vertex.tangent = vector;

			vector.x = mesh->mBitangents[i].x;
			vector.y = mesh->mBitangents[i].y;
			vector.z = mesh->mBitangents[i].z;
			vertex.biTangent = vector;

			vertex.colour = glm::vec3(1.0f, 1.0f, 1.0f);

			if (mesh->mTextureCoords[0]) { // does the mesh contain texture coordinates? // determine colour here
				glm::vec2 vec;
				vec.x = mesh->mTextureCoords[0][i].x;
				vec.y = mesh->mTextureCoords[0][i].y;
				vertex.uv = vec;
			}
			else
				vertex.uv = glm::vec2(0.0f, 0.0f);


			vertices.push_back(vertex);
		}

		return vertices;
	}
	std::vector<GLuint> Model::assembleIndices(aiMesh* mesh){
		std::vector<GLuint> indices;

		for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
			aiFace face = mesh->mFaces[i];
			for (unsigned int j = 0; j < face.mNumIndices; j++)
				indices.push_back(face.mIndices[j]);
		}

		return indices;
	}

	std::vector<Texture2D*> Model::assembleMaterials(aiMesh* mesh, const aiScene* scene){
		std::vector<Texture2D*> textures;

		if (mesh->mMaterialIndex >= 0) { 

			aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

			std::vector<Texture2D*> diffuseMaps = loadMaterialTextures(material,
				aiTextureType_DIFFUSE, "texture_diffuse", 0);
			std::vector<Texture2D*> roughnessMaps = loadMaterialTextures(material,
				aiTextureType_DIFFUSE_ROUGHNESS, "texture_roughness", 1);
			std::vector<Texture2D*> normalMaps = loadMaterialTextures(material,
				aiTextureType_NORMALS, "texture_normal", 2);
			std::vector<Texture2D*> emissionMaps = loadMaterialTextures(material,
				aiTextureType_EMISSIVE, "texture_emission", 3);

			textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
			textures.insert(textures.end(), roughnessMaps.begin(), roughnessMaps.end());
			textures.insert(textures.end(), normalMaps.begin(), normalMaps.end());
			textures.insert(textures.end(), emissionMaps.begin(), emissionMaps.end());

		}

		return textures;
	}
	std::vector<Texture2D*> Model::loadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName, int slot){
		std::vector<Texture2D*> textures;

		if (mat->GetTextureCount(type) == 0) {
			glm::vec4 colourFloat = glm::vec4(0.0f);
			float secondaryFactor = 0.0f;
			switch (type) {
			case aiTextureType_DIFFUSE: {
				aiColor4D albedoFactor(1.0f, 1.0f, 1.0f, 1.0f);
				mat->Get(AI_MATKEY_COLOR_DIFFUSE, albedoFactor);
				colourFloat = glm::vec4(albedoFactor[0], albedoFactor[1], albedoFactor[2], albedoFactor[3]);
				break;
			}
			case aiTextureType_DIFFUSE_ROUGHNESS: {
				ai_real metallic = 1.0f; ai_real roughness = 1.0f;
				mat->Get(AI_MATKEY_METALLIC_FACTOR, metallic);
				mat->Get(AI_MATKEY_ROUGHNESS_FACTOR, roughness);
				colourFloat = glm::vec4(1.0f, roughness, metallic, 1.0 - glm::sqrt(roughness));
				break;
			}
			case aiTextureType_NORMALS: {
				colourFloat = glm::vec4(0.5f, 0.5f, 1.0f, 1.0f);
				break;
			}
			case aiTextureType_EMISSIVE: {
				aiColor3D emissionColor(0.0f, 0.0f, 0.0f);             ai_real emissionFactor = 1.0f;
				mat->Get(AI_MATKEY_COLOR_EMISSIVE, emissionColor);
				mat->Get(AI_MATKEY_EMISSIVE_INTENSITY, emissionFactor);
				colourFloat = glm::vec4(emissionColor.r, emissionColor.g, emissionColor.b, emissionFactor);
				secondaryFactor = emissionFactor;
				break;
			}
			default: {
				colourFloat = glm::vec4(1.0f);
				break;
			}
			}

			Texture2D* newTexture; newTexture = new Texture2D();

			// feed args
			Texture2D::texture2Dargument newArg;
			newArg.hasMipmaps = false;
			newArg.TEXTURE_MIN_FILTER = GL_NEAREST;
			newArg.TEXTURE_MAG_FILTER = GL_NEAREST;

			newTexture->argument = newArg;
			newTexture->factor = secondaryFactor;
			// create
			newTexture->create(colourFloat, typeName.c_str(), slot);

			textures.push_back(newTexture);
			#if debugPrint == 1
			std::cout << "> loaded material (colour): " << "r:  "<< colourFloat.r << " g: " << colourFloat.g << " b: " << colourFloat.b << " | type: " << typeName << std::endl;
			#endif
		}
		else {
			for (unsigned int i = 0; i < mat->GetTextureCount(type); i++) {

				aiString str; // str is path
				mat->GetTexture(type, i, &str);
				bool skip = false;
				for (unsigned int j = 0; j < loadedTexture.size(); j++) {
					// check if already exsists, if so pushback texture and break
					if (loadedTexPath[j] == str.C_Str()) {// dont have a thing for that yet
						textures.push_back(loadedTexture[j]);
						skip = true;
						break;
					}
				}
				if (!skip) {
					std::string path = directory + "/" + str.C_Str();

					// create the texture and attempt to load path
					Texture2D* newTexture; newTexture = new Texture2D();

					// feed args
					Texture2D::texture2Dargument newArg;
					newArg.hasMipmaps = true;
					newArg.TEXTURE_MIN_FILTER = GL_LINEAR_MIPMAP_LINEAR;
					newArg.TEXTURE_MAG_FILTER = GL_LINEAR;

					newTexture->argument = newArg;

					newTexture->create(path.c_str(), typeName.c_str(), slot);
					//newTexture->create(glm::vec4(1.0, 0.0, 0.0, 1.0), typeName.c_str(), slot);

					//path.c_str(), typeName.c_str(), slot

					if (type == aiTextureType_EMISSIVE) {
						ai_real emissionFactor = 1.0f;
						mat->Get(AI_MATKEY_EMISSIVE_INTENSITY, emissionFactor);
						newTexture->factor = emissionFactor;
					}


					// detect failure and push def value (if not diffuse)
					if (newTexture->failed && type != aiTextureType_DIFFUSE) {
						glm::vec4 colourFloat = glm::vec4(0.0f);
						switch (type) {
						case aiTextureType_DIFFUSE_ROUGHNESS: { colourFloat = glm::vec4(1.0f, 1.0f, 0.0f, 0.0f); break; }
						case aiTextureType_NORMALS: { colourFloat = glm::vec4(0.5f, 0.5f, 1.0f, 1.0f); break; }
						case aiTextureType_EMISSIVE:{ colourFloat = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f); break;}
						default: { colourFloat = glm::vec4(1.0f); break; }
						}

						// force the texture to recreate with colour
						newTexture->Delete();

						newArg.hasMipmaps = false;
						newArg.TEXTURE_MIN_FILTER = GL_NEAREST;
						newArg.TEXTURE_MAG_FILTER = GL_NEAREST;
						newTexture->argument = newArg;

						// should carry on the prior value
						//newTexture->factor = nFactor;

						newTexture->create(colourFloat, typeName.c_str(), slot);
					}

					// push texture
					textures.push_back(newTexture);
					loadedTexture.push_back(newTexture);
					loadedTexPath.push_back(str.C_Str());

					#if debugPrint == 1
					std::cout << "> loaded material (texture): " << path << " | type: " << typeName << std::endl;
					#endif


					
				}
			}
		}

		return textures;
	}
}