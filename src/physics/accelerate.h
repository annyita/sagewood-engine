#pragma once

#include <glm/glm.hpp>

namespace sage {


	class accelerate{
	public:

        struct cascade {
            glm::vec4 ps; // pos & scale 8
			uint64_t albedoHandle; // 16
			uint64_t emissiveHandle; // 24
        };


	private:

	};
}