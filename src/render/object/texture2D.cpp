#include "texture2D.h"

#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

#include <util/imageResize.h>

#include <iostream>

namespace sage {
	

	Texture2D::Texture2D() {

	}

	Texture2D::~Texture2D() {
		Delete();
	}

	void Texture2D::create(glm::vec4 colour, const char* type, GLuint slot){
		this->type = type;
		this->slot = slot;

		fillColour(colour);
		generateTexture();
	}
	
	void Texture2D::create(const char* file, const char* type, GLuint slot){
		path = file;
		this->type = type;
		this->slot = slot;
		loadData(file);
		generateTexture();
	}

	void Texture2D::Bind(){
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D, ID);
	}

	void Texture2D::Bind(GLuint slot){
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D, ID);
	}

	void Texture2D::Unbind(){
		glBindTexture(GL_TEXTURE_2D, 0);
	}

	void Texture2D::resize(int width, int height){
		/**/
		unsigned char* obytes = (unsigned char*)malloc(width * height * numColCh);
		imageResize::resize2D(bytes, widthImg, heightImg, numColCh, obytes, width, height);
		if (freeable && bytes) stbi_image_free(bytes);
		bytes = obytes; widthImg = width; heightImg = height;

		freeable = true;
		
		Delete();
		generateTexture();
	}

	void Texture2D::loadData(const char* file){
		stbi_set_flip_vertically_on_load(argument.flipVertical);
		bytes = stbi_load(path.c_str(), &widthImg, &heightImg, &numColCh, 0);

		freeable = true;

		// fallback
		if (!bytes) { // true
			std::cout << "\nFailed to load texture: " << path << "\n" << std::endl;
			static unsigned char fallbackPixel[] = {
				255, 0, 255, 0, 0, 0, 255, 0, 255, 0, 0, 0,            // row 1
				0, 0, 0, 255, 0, 255, 0, 0, 0, 255, 0, 255,            // row 2
				255, 0, 255, 0, 0, 0, 255, 0, 255, 0, 0, 0,            // row 3
				0, 0, 0, 255, 0, 255, 0, 0, 0, 255, 0, 255,            // row 4
			};
			widthImg = 4; heightImg = 4; numColCh = 3;
			bytes = fallbackPixel;

			failed = true;
			freeable = false;
		}

		if (numColCh == 4)format = GL_RGBA;
		else if (numColCh == 3) format = GL_RGB;
		else if (numColCh == 2) format = GL_RG;
		else if (numColCh == 1) format = GL_RED;
	}

	void Texture2D::fillColour(glm::vec4 colour){
		bytes = 0;

		unsigned char r = floatToByteRGB(colour.x);
		unsigned char g = floatToByteRGB(colour.y);
		unsigned char b = floatToByteRGB(colour.z);
		unsigned char a = floatToByteRGB(colour.w);


		unsigned char fallbackPixel[] = { r , g, b , a };
		bytes = fallbackPixel;

		path = "NULL";

		freeable = false;

		widthImg  = 1;
		heightImg = 1;
		numColCh =  4;

		format = GL_RGBA;

	}

	void Texture2D::generateTexture(){
		//return;
		glGenTextures(1, &ID);
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D, ID);

		// set parameters
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, argument.TEXTURE_MIN_FILTER);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, argument.TEXTURE_MAX_FILTER);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, argument.TEXTURE_WRAP_S);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, argument.TEXTURE_WRAP_T);

		//glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		// generate texture
		glTexImage2D(
			GL_TEXTURE_2D,
			0,
			format,
			widthImg,
			heightImg,
			0,
			format,
			argument.INTERNAL_FORMAT,
			bytes
		);

		if (argument.hasMipmaps) glGenerateMipmap(GL_TEXTURE_2D);

		// free image
		if (freeable && bytes) stbi_image_free(bytes);

		// get texture handle
		if (GLAD_GL_ARB_bindless_texture) {
			textureHandle = glGetTextureHandleARB(ID);
			glMakeTextureHandleResidentARB(textureHandle);
		}
		// unbind
		glBindTexture(GL_TEXTURE_2D, 0);
	}

	void Texture2D::Delete(){
		if (GLAD_GL_ARB_bindless_texture) 
			glMakeTextureHandleNonResidentARB(textureHandle);
		
		if (ID != 0) {
			glDeleteTextures(1, &ID);
			ID = 0;
		}
	}

}