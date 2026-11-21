#pragma once

#include <glm/glm.hpp>
#include <render/shader/Shader.h>
#include <util/swMath.h>

#include <vector>

#include <random>

#include <render/renderUtils/RenderQuad.h>

namespace sage {

	class ssao{
	public:

		// rendering

		// reconstructs gbuffer (great for forward & still needs depth)
		static void drawReconstructed(GLuint &gDepthID) {
			glBindFramebuffer(GL_FRAMEBUFFER, ssaoFBO);

			// clear ssao buffer
			glClear(GL_COLOR_BUFFER_BIT);

			// half res
			//glViewport(0, 0, ssaoWidth / 2, ssaoHeight / 2);
			
			ssaoShader.Activate();
			ssaoShader.setTexture2D(0, gDepthID);
			ssaoShader.setTexture2D(1, noiseTextureID);
			ssaoShader.setVec2(2, noiseScale);

			// send the kernel to the shader (to be quite frank i hate this way of doing uniform arrays but whatever)
			for (unsigned int i = 0; i < 64; i++){
				ssaoShader.setVec3(("samples[" + std::to_string(i) + "]").c_str(), ssaoKernels[i]);
			}

			RenderQuad::draw();

			glBindFramebuffer(GL_FRAMEBUFFER, ssaoblurFBO);
			// set full res
			//glViewport(0, 0, ssaoWidth, ssaoHeight);

			ssaoBlurShader.Activate();
			ssaoBlurShader.setTexture2D(0, ssaoColour);

			RenderQuad::draw();

			// make sure i unbind 
			//glBindTexture(GL_TEXTURE_2D, 0);
			glBindFramebuffer(GL_FRAMEBUFFER, 0);
		}

		// initialization, cleanup, and resize

		static void createSSAO(int width, int height) {
			ssaoWidth = width;
			ssaoHeight = height;

			//int hWidth = width / 2;
			//int hHeight = height / 2;

			noiseScale = glm::vec2(width / 4, height / 4);

			// load shader
			ssaoShader.LoadShader("Asset/Shader/generic/renderquad.vert", "Asset/Shader/post/ssao.frag");
			ssaoBlurShader.LoadShader("Asset/Shader/generic/renderquad.vert", "Asset/Shader/post/ssaoBlur.frag");

			// generate SSAO kernel and noise
			std::vector<glm::vec3> ssaoNoise;
			generateSSAOAssets(ssaoKernels, ssaoNoise);

			// NOISE TEXTURE

			// generate texture ID
			glGenTextures(1, &noiseTextureID);
			//glActiveTexture(GL_TEXTURE0 + slot);
			glBindTexture(GL_TEXTURE_2D, noiseTextureID);
			glTexImage2D( GL_TEXTURE_2D, 0, GL_RGB16F, 4, 4, 0, GL_RGB, GL_FLOAT, &ssaoNoise[0]);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

			// unbind texture
			glBindTexture(GL_TEXTURE_2D, 0);
			
			// FBOS & ATTACHMENTS

			// generate FBO
			glGenFramebuffers(1, &ssaoFBO);
			glBindFramebuffer(GL_FRAMEBUFFER, ssaoFBO);
	
			// generate attachments
			glGenTextures(1, &ssaoColour);
			glBindTexture(GL_TEXTURE_2D, ssaoColour);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width, height, 0, GL_RED, GL_FLOAT, NULL);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ssaoColour, 0);
		
			glGenFramebuffers(1, &ssaoblurFBO);
			glBindFramebuffer(GL_FRAMEBUFFER, ssaoblurFBO);

			// generate attachments
			glGenTextures(1, &ssaoBlurColour);
			glBindTexture(GL_TEXTURE_2D, ssaoBlurColour);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width, height, 0, GL_RED, GL_FLOAT, NULL);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

			glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ssaoBlurColour, 0);


			// unbind fbo
			glBindFramebuffer(GL_FRAMEBUFFER, 0);

			created = true;
		}

		static void cleanupSSAO() {
			glDeleteTextures(1, &noiseTextureID);
			glDeleteFramebuffers(1, &ssaoFBO);
			glDeleteFramebuffers(1, &ssaoblurFBO);
			glDeleteTextures(1, &ssaoColour);
			glDeleteTextures(1, &ssaoBlurColour);

			ssaoShader.Delete();
			ssaoBlurShader.Delete();
			ssaoKernels.clear();

			created = false;
		}

		static void resize(int width, int height) {
			if (!created) return;

			ssaoWidth = width;
			ssaoHeight = height;

			//int hWidth = width / 2;
			//int hHeight = height / 2;

			noiseScale = glm::vec2(width / 4, height / 4);

			glBindTexture(GL_TEXTURE_2D, ssaoColour);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width, height, 0, GL_RED, GL_FLOAT, NULL);

			glBindTexture(GL_TEXTURE_2D, ssaoBlurColour);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, width, height, 0, GL_RED, GL_FLOAT, NULL);
			
			glBindTexture(GL_TEXTURE_2D, 0);
			glBindFramebuffer(GL_FRAMEBUFFER, 0);
		}

		// ssao colour // ill just expose this by making it public
		inline static GLuint ssaoColour = 0;
		inline static GLuint ssaoBlurColour = 0;

	private:

		inline static bool created = false;

		// ill add blur after

		// ssao noise texture
		inline static GLuint noiseTextureID = 0;

		// FBOs & attachments
		inline static GLuint ssaoFBO = 0;
		inline static GLuint ssaoblurFBO = 0;

		// Shaders
		inline static Shader ssaoShader;
		inline static Shader ssaoBlurShader;

		// kernel
		inline static std::vector<glm::vec3> ssaoKernels;
		inline static glm::vec2 noiseScale{0.0, 0.0};

		inline static int ssaoWidth = 1, ssaoHeight = 1;

		// generate SSAO kernel and noise
		static void generateSSAOAssets(std::vector<glm::vec3>& kernels, std::vector<glm::vec3>& noise) {
			// random
			std::uniform_real_distribution<float> randomFloats(0.0, 1.0); // generates random floats between 0.0 and 1.0
			std::default_random_engine generator;

			kernels = getSSAOKernel(randomFloats, generator);
			noise = getSSAONoise(randomFloats, generator);
		}

		static std::vector<glm::vec3> getSSAOKernel(std::uniform_real_distribution<float>& randomFloats, std::default_random_engine& generator) {
			//std::uniform_real_distribution<float> randomFloats(0.0, 1.0); // generates random floats between 0.0 and 1.0
			//std::default_random_engine generator;
			std::vector<glm::vec3> ssaoKernel;
			for (unsigned int i = 0; i < 64; i++) {

				glm::vec3 sample(
					randomFloats(generator) * 2.0 - 1.0,
					randomFloats(generator) * 2.0 - 1.0,
					randomFloats(generator)
				);

				sample = glm::normalize(sample);
				sample *= randomFloats(generator);

				float scale = static_cast<float>(i) / 64.0f;
				scale = swMath::lerp(0.1f, 1.0f, scale * scale);
				sample *= scale;

				ssaoKernel.push_back(sample);

			}
			return ssaoKernel;
		}

		static std::vector<glm::vec3> getSSAONoise(std::uniform_real_distribution<float>& randomFloats, std::default_random_engine& generator) {
			std::vector<glm::vec3> ssaoNoise;
			for (unsigned int i = 0; i < 16; i++) {
				glm::vec3 noise(
					randomFloats(generator) * 2.0 - 1.0,
					randomFloats(generator) * 2.0 - 1.0,
					0.0f
				);

				ssaoNoise.push_back(noise);
			}

			return ssaoNoise;
		}

	};
}