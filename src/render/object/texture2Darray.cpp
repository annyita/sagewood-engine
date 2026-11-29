#include "texture2Darray.h"

#include <stb/stb_image.h>

namespace sage {
	Texture2Darray::Texture2Darray(){

	}
	Texture2Darray::~Texture2Darray(){
		Delete();
	}
	
	void Texture2Darray::create(std::vector<std::string>& paths, const char* type, GLsizei width, GLsizei height, GLuint slot){
		this->slot = slot;
		this->type = type;

		glGenTextures(1, &ID);
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D_ARRAY, ID);

		GLsizei layerCount = static_cast<GLsizei>(paths.size());
		GLsizei mips = 1;
		if (argument.hasMipmaps) mips = 1 + std::floor(std::log2(std::max(width, height))); // broke

		// allocate some storage for the texture array 
		glTexStorage3D(GL_TEXTURE_2D_ARRAY, mips, GL_RGBA8, width, height, layerCount);

		stbi_set_flip_vertically_on_load(argument.flipVertical);

		// upload each layer
		for (size_t i = 0; i < layerCount; i++){

			int widthImg, heightImg, numColCh; 
			unsigned char* data = stbi_load(paths[i].c_str(), &widthImg, &heightImg, &numColCh, 4); // the 4 forces rgba
		
			// temporary, width, height check... need to check if data is not equal and scale it with resize
			if (!data || widthImg != width || heightImg != height) continue;

			glTexSubImage3D(
				GL_TEXTURE_2D_ARRAY,	  // type
				0,						  // mip lvl
				0, 0, i,				  // xyz offset
				width, height,			  // res
				1,						  // depth
				GL_RGBA,				  // format
				argument.INTERNAL_FORMAT, // internal format
				data				      // image data
			);
		
			stbi_image_free(data);
		}

		// set parameters
		glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, argument.TEXTURE_MIN_FILTER);
		glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, argument.TEXTURE_MAG_FILTER);
		glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, argument.TEXTURE_WRAP_S);
		glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, argument.TEXTURE_WRAP_T);

		if (argument.hasMipmaps) glGenerateMipmap(GL_TEXTURE_2D_ARRAY);

		// get texture handle
		if (GLAD_GL_ARB_bindless_texture) {
			textureHandle = glGetTextureHandleARB(ID);
			glMakeTextureHandleResidentARB(textureHandle);
		}

		// unbind
		glBindTexture(GL_TEXTURE_2D_ARRAY, 0);

	}
	void Texture2Darray::Delete(){
		if (GLAD_GL_ARB_bindless_texture)
			glMakeTextureHandleNonResidentARB(textureHandle);

		if (ID != 0) {
			glDeleteTextures(1, &ID);
			ID = 0;
		}
	}

	void Texture2Darray::Bind(){
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D_ARRAY, ID);
	}

	void Texture2Darray::Bind(GLuint slot){
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D_ARRAY, ID);
	}

	void Texture2Darray::Unbind(){
		glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
	}

}