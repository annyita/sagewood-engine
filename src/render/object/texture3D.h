#pragma once

#include <core/swGL.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <string>

namespace sage {

	int sizeFromPath(std::string path);

	class Texture3D{
	public:

		struct texture3Dargument {
			bool flipVertical = false;
			bool hasMipmaps = true;
			int mipCount = -1;
			GLenum TEXTURE_MIN_FILTER = GL_LINEAR_MIPMAP_LINEAR;
			GLenum TEXTURE_MAG_FILTER = GL_LINEAR;
			GLenum TEXTURE_WRAP_S = GL_CLAMP_TO_EDGE;
			GLenum TEXTURE_WRAP_T = GL_CLAMP_TO_EDGE;
			GLenum TEXTURE_WRAP_R = GL_CLAMP_TO_EDGE;
			// best not to touch this one
			GLenum INTERNAL_FORMAT = GL_UNSIGNED_BYTE;
		};

		texture3Dargument argument;

		Texture3D();
		~Texture3D();

		Texture3D(const Texture3D&) = delete;
		Texture3D& operator=(const Texture3D&) = delete;

		GLuint fetchID() const { return ID; };
		GLuint fetchSlot() const { return slot; };
		uint64_t fetchTextureHandle() const { return textureHandle; };
		uint64_t fetchImageHandle() const { return imageHandle; };
		std::string fetchPath() const { return path; };
		std::string fetchType() const { return type; };

		void createTexture(const char* path, const char* type, GLuint slot);
		void createImage(int w, int h, int d, const char* type, GLuint slot, GLenum format);
		void Delete();

		void Bind(); // assumes slot
		void Bind(GLuint slot);
		void Unbind();

		int width = 0; int height = 0; int depth = 0;

	private:
		GLuint ID = 0;
		uint64_t textureHandle = 0; // for bindless
		GLuint64 imageHandle = 0;
		GLuint slot = 0;

		std::string path = "NULL";
		std::string type = "NULL";
	};
}
