#pragma once

#include <render/buffer/SSBO.h>
#include <glm/glm.hpp>

#include <vector>

namespace sage {
	class swLights{
	public:

		enum lightTypes{
			TYPE_POINT       = 0,
			TYPE_SPOTLIGHT   = 1,
			TYPE_DIRECTIONAL = 2,
		};

		struct light {
			glm::vec4 colourintensity = glm::vec4(1.0f); // 16 (colour + intensity)
			glm::vec4 positionRadius = glm::vec4(0.0f); // 32
			glm::vec4 direction = glm::vec4(0.0f); // 48
			float attenuation = 0.0f; // 52
			float pad  = 0.0; // 56
			float pad2 = 0.0; // 60
			int type = TYPE_POINT; // 64
		};

		static std::vector<light> lights;
		static std::vector<uint64_t> IDs;

		static void create(GLint slot);
		static void destroy();

		static void createLight(light nLight, uint64_t ID);
		static void deleteLight(light nLight, uint64_t ID);

		static void upload();
		static void clear();

	private:
		static SSBO LIGHTSSBO;
	};

}