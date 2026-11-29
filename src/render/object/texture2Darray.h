#pragma once

#include <core/swGL.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <string>

#include <vector>

namespace sage {
	class Texture2Darray{
	public:

		struct texture2DarrayArgument {
			bool flipVertical = false;
			bool hasMipmaps = true;
			GLenum TEXTURE_MIN_FILTER = GL_LINEAR_MIPMAP_LINEAR;
			GLenum TEXTURE_MAG_FILTER = GL_LINEAR;
			GLenum TEXTURE_WRAP_S = GL_REPEAT;
			GLenum TEXTURE_WRAP_T = GL_REPEAT;
			// best not to touch this one
			GLenum INTERNAL_FORMAT = GL_UNSIGNED_BYTE;
		};

		texture2DarrayArgument argument;

		Texture2Darray();
		~Texture2Darray();

		Texture2Darray(const Texture2Darray&) = delete;
		Texture2Darray& operator=(const Texture2Darray&) = delete;


		void create(std::vector<std::string>& paths, const char* type, GLsizei width, GLsizei height, GLuint slot);
		void Delete();

		void Bind(); // assumes slot
		void Bind(GLuint slot);
		void Unbind();

		GLuint fetchID() const { return ID; };
		GLuint fetchSlot() const { return slot; };
		uint64_t fetchTextureHandle() const { return textureHandle; };
		std::string fetchType() const { return type; };

	private:
		GLuint ID = 0;
		uint64_t textureHandle = 0; // for bindless
		GLuint slot = 0;

		std::string type = "NULL";
	};
}