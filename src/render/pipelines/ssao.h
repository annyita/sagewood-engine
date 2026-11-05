#pragma once

#include <glm/glm.hpp>

#include <util/swMath.h>

#include <vector>

#include <random>


namespace sage {

	class ssao{
	public:

		static void generateSSAOAssets(std::vector<glm::vec3> &kernels, std::vector<glm::vec3> &noise) {
			// random
			std::uniform_real_distribution<float> randomFloats(0.0, 1.0); // generates random floats between 0.0 and 1.0
			std::default_random_engine generator;

			kernels = getSSAOKernel(randomFloats, generator);
			noise = getSSAONoise(randomFloats, generator);
		}

	private:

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