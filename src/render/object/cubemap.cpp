#include "cubemap.h"

#include<fstream>
#include<sstream>
#include<vector>

#include <stb/stb_image.h>

namespace sage {
	
	Cubemap::Cubemap(){
	
	}

	Cubemap::~Cubemap(){
		Delete();
	}
	
	void Cubemap::create(const char* root, const char* filename, const char* type, GLuint slot){
		this->filename = filename;
		this->root = root;
		this->type = type;
		this->slot = slot;

		std::vector<std::string> paths;

		paths.reserve(6);

		std::ifstream SkyboxJson(std::string(root) + filename);
		if (SkyboxJson.is_open()) {
			nlohmann::json SkyboxJsonData;
			SkyboxJson >> SkyboxJsonData;
			SkyboxJson.close();

			for (int i = 0; i < 6; i++)
				paths[i] = std::string(root) + SkyboxJsonData[0]["Faces"][i].get<std::string>();
		}

		glGenTextures(1, &ID);
		glBindTexture(GL_TEXTURE_CUBE_MAP, ID);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, argument.TEXTURE_MAG_FILTER);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, argument.TEXTURE_MIN_FILTER);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, argument.TEXTURE_WRAP_S);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, argument.TEXTURE_WRAP_T);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, argument.TEXTURE_WRAP_R);
		glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_CUBE_MAP_SEAMLESS, argument.isSeamless);

		int width, height, numColCh;
		for (unsigned int i = 0; i < 6; i++){
			unsigned char* data = stbi_load(paths[i].c_str(), &width, &height, &numColCh, 0);
			if (data){
				stbi_set_flip_vertically_on_load(argument.flipVertical);

				GLenum format = GL_RGB;
				if (numColCh == 4)format = GL_RGBA;
				else if (numColCh == 3) format = GL_RGB;
				else if (numColCh == 2) format = GL_RG;
				else if (numColCh == 1) format = GL_RED;

				glTexImage2D(
					GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
					0,
					format,
					width,
					height,
					0,
					format,
					GL_UNSIGNED_BYTE,
					data
				);
			}

			stbi_image_free(data);
		}

		if (argument.hasMipmaps) glGenerateMipmap(GL_TEXTURE_CUBE_MAP);

		if (GLAD_GL_ARB_bindless_texture) {
			textureHandle = glGetTextureHandleARB(ID);
			glMakeTextureHandleResidentARB(textureHandle);
		}

	}

	void Cubemap::Delete(){
		if (GLAD_GL_ARB_bindless_texture)
			glMakeTextureHandleNonResidentARB(textureHandle);

		if (ID != 0) {
			glDeleteTextures(1, &ID);
			ID = 0;
		}
	}

	void Cubemap::Bind(){
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D, ID);
	}
	
	void Cubemap::Bind(GLuint slot){
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D, ID);
	}
	
	void Cubemap::Unbind(){
		glBindTexture(GL_TEXTURE_2D, 0);
	}
}