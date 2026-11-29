#pragma once

#include <render/shader/Shader.h>

// consider texture3D array instead of induvidual texture handles
// would be much more compatible and quicker
#include <render/object/texture3D.h>

#include <physics/accelerate.h>
#include <util/transform.h>
#include <vector>
#include <array>

namespace sage {

	class vxgi{
	public:

		static void create() {
			//cascades.reserve(1);
			//albedoVolume.reserve(1);
			// 5 cascades
			pushCascade(256, 20,  0,  0); // 512
			pushCascade(256, 40,  1,  1);
			pushCascade(256, 80,  2,  2); // 256
			pushCascade(256, 160, 3,  3); // 256
			//pushCascade(128, 320, 9, 10, 11, 3);

		}

		static void destroy() {
			for (size_t i = 0; i < albedoVolume.size(); i++){
				albedoVolume[i]->Delete();
				delete albedoVolume[i];
				albedoVolume[i] = nullptr;
			}
			//albedoVolume.clear();

			//cascades.clear();
		}

		// just slapping these together to have a working build, very bad to do this way but oh well
		// for shaders

		static void updateClips(glm::vec3 p) {
			for (int i = 0; i < positionScale.size(); ++i) {
				glm::vec3 np = p;
				np = transform::snapToGrid(np, positionScale[i].w * 0.5);
				if (glm::vec3(positionScale[i]) != np) {
					// dirty
					positionScale[i] = glm::vec4(np, positionScale[i].w);
					//dirties[i] = true;

					//std::cout << "abcdefg" << std::endl;
				}
			}
		}

		// will split these seperate

		inline static std::array<Texture3D*,4> albedoVolume;
		inline static std::array<glm::vec4, 4> positionScale;

	private:
		//inline static bool created = false;

		static void pushCascade(int res, float size, GLuint slotALB, int index) {
			delete albedoVolume[index];

			albedoVolume[index] = new Texture3D();
			albedoVolume[index]->argument.INTERNAL_FORMAT = GL_RGBA16F; // GL_RGBA16F GL_RGBA8
			albedoVolume[index]->argument.hasMipmaps = true;
			albedoVolume[index]->argument.mipCount = 4;

			//albedoVolume[index]->argument.TEXTURE_MIN_FILTER = GL_NEAREST_MIPMAP_NEAREST;
			//albedoVolume[index]->argument.TEXTURE_MAG_FILTER = GL_NEAREST;

			albedoVolume[index]->createImage(res, res, res, "vx", slotALB, GL_RGBA16F);

			positionScale[index] = glm::vec4(0.0, 0.0, 0.0, size);
		}

	};

}