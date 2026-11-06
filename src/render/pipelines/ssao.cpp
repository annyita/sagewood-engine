#include "ssao.h"

namespace sage {

	GLuint ssao::ssaoColour = 0;
	GLuint ssao::ssaoBlurColour = 0;
	GLuint ssao::noiseTextureID = 0;
	GLuint ssao::ssaoFBO = 0;
	GLuint ssao::ssaoblurFBO = 0;
	Shader ssao::ssaoShader;
	Shader ssao::ssaoBlurShader;
	std::vector<glm::vec3> ssao::ssaoKernels;
	glm::vec2 ssao::noiseScale = glm::vec2(0.0f);
	int ssao::ssaoWidth = 1;
	int ssao::ssaoHeight = 1;
}