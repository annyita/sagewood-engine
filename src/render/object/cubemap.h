#pragma once

#include <core/swGL.h>
#include <GLFW/glfw3.h>

#include <json/json.hpp>
#include <string>

namespace sage {

	class Cubemap{
	public:

		struct cubemapArgument {
			bool flipVertical = false;
			bool hasMipmaps = true;
			GLenum TEXTURE_MIN_FILTER = GL_LINEAR_MIPMAP_LINEAR;
			GLenum TEXTURE_MAG_FILTER = GL_LINEAR;
			GLenum TEXTURE_WRAP_S = GL_REPEAT;
			GLenum TEXTURE_WRAP_T = GL_REPEAT;
			GLenum TEXTURE_WRAP_R = GL_REPEAT;
			GLenum isSeamless = GL_TRUE;
		};

		cubemapArgument argument;

		Cubemap();
		~Cubemap();

		Cubemap(const Cubemap&) = delete;
		Cubemap& operator=(const Cubemap&) = delete;

		void create(const char* root, const char* filename, const char* type, GLuint slot);
		void Delete();

		void Bind(); // assumes slot
		void Bind(GLuint slot);
		void Unbind();

		GLuint fetchID() const { return ID; };
		GLuint fetchSlot() const { return slot; };
		uint64_t fetchTextureHandle() const { return textureHandle; };
		std::string fetchType() const { return type; };
		std::string fetchPath() const { return (root + filename); };

	private:
		GLuint ID = 0;
		uint64_t textureHandle; // for bindless
		GLuint slot = 0;

		std::string type = "NULL";
		std::string filename = "NULL";
		std::string root = "NULL";
	};

}