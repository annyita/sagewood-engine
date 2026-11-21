#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>
#include <iostream>

#include <render/renderUtils/RenderQuad.h>
#include <render/shader/Shader.h>

namespace sage {

	class hbuffer{
	public:

		static void create(int width, int height) {
			glGenFramebuffers(1, &hfbo);
			glBindFramebuffer(GL_FRAMEBUFFER, hfbo);

			glGenTextures(1, &hColour);
			glBindTexture(GL_TEXTURE_2D, hColour);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGBA, GL_FLOAT, NULL);
			//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, hColour, 0);


			unsigned int attachments[1] = { GL_COLOR_ATTACHMENT0 };
			glDrawBuffers(1, attachments);

			if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
				std::cout << "Framebuffer not complete" << std::endl;
			glBindFramebuffer(GL_FRAMEBUFFER, 0);

			historyShader.LoadShader("Asset/Shader/generic/renderquad.vert", "Asset/Shader/post/historypass.frag");

			created = true;
		}

		static void Delete() {
			glDeleteFramebuffers(1, &hfbo);
			glDeleteTextures(1, &hColour);

			hfbo = 0;
			hColour = 0;

			historyShader.Delete();

			created = false;
		}

		static void resize(int width, int height) {
			if (!created) return;

			glBindTexture(GL_TEXTURE_2D, hColour);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB16F, width, height, 0, GL_RGBA, GL_FLOAT, NULL);
			glBindTexture(GL_TEXTURE_2D, 0);
		}

		static void captureHistory(GLuint colour) {
			glBindFramebuffer(GL_FRAMEBUFFER, hfbo);

			historyShader.Activate();
			historyShader.setTexture2D(0, colour);

			RenderQuad::draw();

			glBindFramebuffer(GL_FRAMEBUFFER, 0);
		}


		inline static GLuint hfbo = 0;
		inline static GLuint hColour = 0;

		inline static Shader historyShader;
	private:

		inline static bool created = false;

	};
}