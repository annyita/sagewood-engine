#pragma once

#include <glm/glm.hpp>

namespace sage {

	class swMath{
	public:

		// you may wanna use half extents, this is just here cause im lazy and dont wanna rewrite this a lot
		static void calculateMinMax(glm::vec3 p, glm::vec3 e, glm::vec3& outMin, glm::vec3& outMax) {
			outMin = p - e;
			outMax = p + e;
		}

		// interpolation functions, first two are the same, just different names
		static float lerp(float a, float b, float f) {
			return a + f * (b - a);
		}

		static float mix(float a, float b, float f) {
			return a + f * (b - a);
		}
		// interpolation functions

		struct swVec4 {
			float x = 0.0;
			float y = 0.0;
			float z = 0.0;
			float w = 0.0;
		};
		struct swVec3 {
			float x = 0.0;
			float y = 0.0;
			float z = 0.0;
		};
		struct swVec2 {
			float x = 0.0;
			float y = 0.0;
		};

		static float fract(float x) {
			return x - std::floor(x);
		}
		static swVec2 fract(swVec2 x) {
			return swVec2(x.x - std::floor(x.x), x.y - std::floor(x.y));
		}
		static swVec3 fract(swVec3 x) {
			return swVec3(x.x - std::floor(x.x), x.y - std::floor(x.y), x.z - std::floor(x.z));
		}
		static swVec4 fract(swVec4 x) {
			return swVec4(x.x - std::floor(x.x), x.y - std::floor(x.y), x.z - std::floor(x.z), x.w - std::floor(x.w));
		}

		static float dot(float a, float b) {
			return (a * b);
		}

		static float dot(swVec2 a, swVec2 b) {
			return (a.x * b.x) + (a.y * b.y);
		}

		static float dot(swVec3 a, swVec3 b) {
			return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
		}

		static float dot(swVec4 a, swVec4 b) {
			return (a.x * b.x) + (a.y * b.y) + (a.z * b.z) + (a.w * b.w);
		}

		static float hash11(float p){
			p = fract(p * .1031);
			p *= p + 33.33;
			p *= p + p;
			return fract(p);
		}
		// im gonna do the next parts with glm to avoid pain
		static float hash12(glm::vec2 p){
			glm::vec3 p3 = glm::fract(glm::vec3(p.x, p.y, p.x) * glm::vec3(0.1031));
			p3 += glm::dot(p3, glm::vec3(p3.y, p3.z, p3.x) + glm::vec3(33.33));
			return fract((p3.x + p3.y) * p3.z);
		}

		static float hash13(glm::vec3 p3){
			p3 = glm::fract(p3 * glm::vec3(0.1031));
			p3 += glm::dot(p3, glm::vec3(p3.z, p3.y, p3.z) + glm::vec3(33.33));
			return glm::fract((p3.x + p3.y) * p3.z);
		}

		static float hash14(glm::vec4 p4){
			p4 = glm::fract(p4 * glm::vec4(0.1031, 0.1030, 0.0973, 0.1099));
			p4 += glm::dot(p4, glm::vec4(p4.w, p4.z, p4.x, p4.y) + glm::vec4(33.33));
			return glm::fract((p4.x + p4.y) * (p4.z + p4.w));
		}

		static glm::vec2 hash23(glm::vec3 p3){
			p3 = glm::fract(p3 * glm::vec3(.1031, .1030, .0973));
			p3 += glm::dot(p3, glm::vec3(p3.y, p3.z, p3.x) + glm::vec3(33.33));
			return glm::fract((glm::vec2(p3.x) + glm::vec2(p3.y, p3.z)) * glm::vec2(p3.z, p3.y));
		}

		static void haltonJitterProjectionMatrix(glm::mat4 &matrix, glm::vec2 jitter, int height, int width) {
			float nJitterX = (jitter.x * 2.0f) / static_cast<float>(width);
			float nJitterY = (jitter.y * 2.0f) / static_cast<float>(height);

			matrix[2][0] += nJitterX;
			matrix[2][1] += nJitterY;

			//return matrix;
		}
	};
}