#pragma once

#include <core/swGL.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <string>

namespace sage {

	class Texture2D{
	public:

		struct texture2Dargument {
			bool flipVertical = false;
			bool hasMipmaps = true;
			GLenum TEXTURE_MIN_FILTER = GL_LINEAR_MIPMAP_LINEAR;
			GLenum TEXTURE_MAG_FILTER = GL_LINEAR;
			GLenum TEXTURE_WRAP_S = GL_REPEAT;
			GLenum TEXTURE_WRAP_T = GL_REPEAT;
			// best not to touch this one
			GLenum INTERNAL_FORMAT = GL_UNSIGNED_BYTE;
		};

		texture2Dargument argument;

		Texture2D();
		~Texture2D();

		Texture2D(const Texture2D&) = delete;
		Texture2D& operator=(const Texture2D&) = delete;

		void create(glm::vec4 colour, const char* type, GLuint slot);
		void create(const char* file, const char* type, GLuint slot);

		void Bind(); // assumes slot
		void Bind(GLuint slot);
		void Unbind();

		void resize(int width, int height);

		void Delete();

		GLuint fetchID() const { return ID; };
		GLuint fetchSlot() const { return slot; };
		uint64_t fetchTextureHandle() const { return textureHandle; };
		std::string fetchType() const { return type; };
		std::string fetchPath() const { return path; };

		float factor = 0.0f;
		bool failed = false;

	private:
		// image data
		unsigned char* bytes; 
		int widthImg, heightImg, numColCh;
		GLenum format = GL_RGB;
		
		std::string path = "NULL";
		std::string type = "NULL";

		GLuint ID;
		uint64_t textureHandle = 0; // for bindless
		GLuint slot = 0;
		bool freeable = false;

		void generateTexture();

		void loadData(const char* file);
		void fillColour(glm::vec4 colour);

		int floatToByteRGB(float input) {
			return (input) >= 1.0 ? 255 : (int)((input) * 256.0);
		}

	};

}