#pragma once
#include <glm/glm.hpp>

namespace sage {

	class Collision	{
	public:

		struct hitResult{
			bool isHit = false;
			glm::vec3 hitpos = glm::vec3(0.0f);
			glm::vec3 normal = glm::vec3(0.0f);
			glm::vec2 uv = glm::vec2(0.0f);
			float distance = 0.0f;
			float depth = 0.0f;
		};

		struct minmax {
			glm::vec3 min;
			glm::vec3 max;
		};

		struct AABB {
			glm::vec3 position = glm::vec3(0.0f);
			glm::vec3 size = glm::vec3(1.0f);
		};

		struct Sphere {
			glm::vec3 position = glm::vec3(0.0f);
			float radius = 1.0f;
		};


		// helpers
		static void returnMinMax(glm::vec3 p, glm::vec3 s, glm::vec3& min, glm::vec3& max);

		// collision tests

			// AABB vs AABB
		static hitResult AABBvsAABB(
			const glm::vec3& posA, const glm::vec3& sizeA,
			const glm::vec3& posB, const glm::vec3& sizeB);

		static hitResult AABBvsPoint(
			const glm::vec3& posA, const glm::vec3& sizeA,
			const glm::vec3& point);

		static hitResult AABBvsSphere(const glm::vec3 posB, const glm::vec3 scaleB, const glm::vec3 pointS, const float radius);

		static hitResult SpherevsSphere( // pent depth would be nice for solvin
			const glm::vec3& P1, const glm::vec3& P2,
			float R1, float R2); // two points and radius

		static bool SphereVsPoint(glm::vec3 spherePoint, float radius, glm::vec3 point);

	private:

	};

}