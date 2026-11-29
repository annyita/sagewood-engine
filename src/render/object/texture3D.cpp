#include "texture3D.h"

#include <sstream>
#include<stb/stb_image.h>
#include <vector>

namespace sage {

	int sizeFromPath(std::string path){
		size_t startPos = path.rfind('_');
		size_t endPos = path.rfind('.');

		if (startPos != std::string::npos && endPos != std::string::npos && startPos < endPos) {
			std::string nstring = path.substr(startPos + 1, endPos - startPos - 1);
			std::stringstream ss(nstring);
			int number = 0;
			ss >> number;
			return number;
		}

		return -1;
	}

	Texture3D::Texture3D(){
	
	}
	
	Texture3D::~Texture3D(){
		Delete();
	}

	void Texture3D::createTexture(const char* path, const char* type, GLuint slot){
		this->path = path;
		this->type = type;
		this->slot = slot;


        int atlasSize = sizeFromPath(path);
        //std::cout << atlasSize <<std::endl;
        if (atlasSize <= 0) return;


        int widthImg, heightImg, numColCh;
        stbi_set_flip_vertically_on_load(argument.flipVertical);

        // load image
        unsigned char* bytes = stbi_load(path, &widthImg, &heightImg, &numColCh, 0);

        bool skipstbi = false;

        if (!bytes) {
            //if (enablePrint) std::cerr << "Failed to load 3D texture: " << path << "\n" << std::endl;
            static unsigned char fallbackPixel[] = {
                255, 0, 255, 0, 0, 0, 255, 0, 255, 0, 0, 0,            // row 1
                0, 0, 0, 255, 0, 255, 0, 0, 0, 255, 0, 255,            // row 2
                255, 0, 255, 0, 0, 0, 255, 0, 255, 0, 0, 0,            // row 3
                0, 0, 0, 255, 0, 255, 0, 0, 0, 255, 0, 255,            // row 4
            };
            widthImg = 4; heightImg = 4; numColCh = 3;
            bytes = fallbackPixel;
            atlasSize = 1; // set to 1 for fallback
            skipstbi = true;
        }

        GLsizei texWidth = atlasSize;
        GLsizei texHeight = atlasSize;

        int slicesX = widthImg / atlasSize;
        int slicesY = heightImg / atlasSize;
        GLsizei texDepth = slicesX * slicesY;

        GLenum format = GL_RGB;
        if (numColCh == 4)format = GL_RGBA;
        else if (numColCh == 1) format = GL_RED;

        std::vector<unsigned char> unpackedBytes(texWidth * texHeight * texDepth * numColCh);
        unsigned char* dst = unpackedBytes.data();

        for (int slice = 0; slice < texDepth; ++slice) {
            int gridX = slice % slicesX;
            int gridY = slice / slicesX;

            for (int row = 0; row < texHeight; ++row) {
                int srcX = gridX * texWidth;
                int srcY = (gridY * texHeight) + row;
                int srcIndex = (srcY * widthImg + srcX) * numColCh;

                std::memcpy(dst, &bytes[srcIndex], texWidth * numColCh);
                dst += texWidth * numColCh;
            }
        }

        width = texWidth;
        height = texHeight;
        depth = texDepth;

        glGenTextures(1, &ID);
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_3D, ID);

        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, argument.TEXTURE_MIN_FILTER);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, argument.TEXTURE_MAG_FILTER);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, argument.TEXTURE_WRAP_S);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, argument.TEXTURE_WRAP_T);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, argument.TEXTURE_WRAP_R);


        glTexImage3D(
            GL_TEXTURE_3D,
            0,
            format,
            texWidth,
            texHeight,
            texDepth,
            0,
            format,
            argument.INTERNAL_FORMAT,
            unpackedBytes.data()
        );
        if (argument.hasMipmaps) glGenerateMipmap(GL_TEXTURE_3D);

        if (!skipstbi) stbi_image_free(bytes); // Deletes the image data as it is already in the OpenGL Texture object

        if (GLAD_GL_ARB_bindless_texture) {
            textureHandle = glGetTextureHandleARB(ID);
            glMakeTextureHandleResidentARB(textureHandle);
            imageHandle = glGetImageHandleARB(ID, 0, GL_FALSE, 0, format);
            glMakeImageHandleResidentARB(imageHandle, GL_READ_WRITE);
        }
        glBindTexture(GL_TEXTURE_3D, 0);
	}

	void Texture3D::createImage(int w, int h, int d, const char* type, GLuint slot, GLenum format){
		width = w; height = h; depth = d;
		this->type = type;
		this->slot = slot;

		glGenTextures(1, &ID);
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_3D, ID);

		glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, argument.TEXTURE_MIN_FILTER);
		glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, argument.TEXTURE_MAG_FILTER);
		glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, argument.TEXTURE_WRAP_S);
		glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, argument.TEXTURE_WRAP_T);
		glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, argument.TEXTURE_WRAP_R);

        GLsizei mips = 1;
        if (argument.hasMipmaps && argument.mipCount == -1) {
            mips = 1 + std::floor(std::log2(std::max(width, std::max(height, std::max(depth, 1))))); // broke     
        }
        if (argument.mipCount != -1) {
            mips = argument.mipCount;
            glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_BASE_LEVEL, 0);
            glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAX_LEVEL, mips - 1);
        }

		glTexStorage3D(GL_TEXTURE_3D, mips, format, width, height, depth);
        if (argument.hasMipmaps && argument.mipCount != -1) glGenerateMipmap(GL_TEXTURE_3D);

		if (GLAD_GL_ARB_bindless_texture) {
			textureHandle = glGetTextureHandleARB(ID);
			glMakeTextureHandleResidentARB(textureHandle);
			imageHandle = glGetImageHandleARB(ID, 0, GL_FALSE, 0, argument.INTERNAL_FORMAT);
			glMakeImageHandleResidentARB(imageHandle, GL_READ_WRITE);
		}

		glBindTexture(GL_TEXTURE_3D, 0);
	}

	void Texture3D::Delete(){
		if (GLAD_GL_ARB_bindless_texture) {
			glMakeTextureHandleNonResidentARB(textureHandle);
			glMakeImageHandleNonResidentARB(imageHandle);

			textureHandle = 0;
			imageHandle = 0;
		}
		glDeleteTextures(1, &ID);
		ID = 0;
	}

    void Texture3D::Bind(){
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_3D, ID);
    }

    void Texture3D::Bind(GLuint slot){
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_3D, ID);
    }


    void Texture3D::Unbind(){
        glBindTexture(GL_TEXTURE_3D, 0);
    }		
}