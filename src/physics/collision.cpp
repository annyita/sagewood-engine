#include "collision.h"

namespace sage {
	
	void Collision::returnMinMax(glm::vec3 p, glm::vec3 s, glm::vec3& min, glm::vec3& max){
		min = p - s,
		max = p + s;
	}

	Collision::hitResult Collision::AABBvsAABB(const glm::vec3& posA, const glm::vec3& sizeA, const glm::vec3& posB, const glm::vec3& sizeB){
		hitResult data;

		// Calculate min and max points for both AABBs
		glm::vec3 AMin = posA - sizeA; // col 
		glm::vec3 AMax = posA + sizeA;
		glm::vec3 BMin = posB - sizeB * 0.5f; // vic
		glm::vec3 BMax = posB + sizeB * 0.5f;

		// Check for overlap on each axis

		bool overlapX = (BMax.x >= AMin.x) && (BMin.x <= AMax.x);
		bool overlapY = (BMax.y >= AMin.y) && (BMin.y <= AMax.y);
		bool overlapZ = (BMax.z >= AMin.z) && (BMin.z <= AMax.z);

		// If there's overlap on all axes, we have a collision
		if (overlapX && overlapY && overlapZ) {
			// set if the AABBs are colliding
			data.isHit = true;

			// calculate the collision point

			// Determine the closest face and push the victim fully outside
			float leftDist = abs(BMax.x - AMin.x);
			float rightDist = abs(BMin.x - AMax.x);
			float bottomDist = abs(BMax.y - AMin.y);
			float topDist = abs(BMin.y - AMax.y);
			float frontDist = abs(BMax.z - AMin.z);
			float backDist = abs(BMin.z - AMax.z);

			// Find the minimum distance
			float minDist = std::min({ leftDist, rightDist, bottomDist, topDist, frontDist, backDist });
			data.depth = minDist; // pent depth???

			if (minDist == leftDist) {
				data.normal = glm::vec3(-1.0f, 0.0f, 0.0f);
				data.hitpos = glm::vec3(AMin.x - sizeB.x * 0.5f, posB.y, posB.z);
			}
			else if (minDist == rightDist) {
				data.normal = glm::vec3(1.0f, 0.0f, 0.0f);
				data.hitpos = glm::vec3(AMax.x + sizeB.x * 0.5f, posB.y, posB.z);
			}
			else if (minDist == bottomDist) {
				data.normal = glm::vec3(0.0f, -1.0f, 0.0f);
				data.hitpos = glm::vec3(posB.x, AMin.y - sizeB.y * 0.5f, posB.z);
			}
			else if (minDist == topDist) {
				data.normal = glm::vec3(0.0f, 1.0f, 0.0f);
				data.hitpos = glm::vec3(posB.x, AMax.y + sizeB.y * 0.5f, posB.z);
			}
			else if (minDist == frontDist) {
				data.normal = glm::vec3(0.0f, 0.0f, -1.0f);
				data.hitpos = glm::vec3(posB.x, posB.y, AMin.z - sizeB.z * 0.5f);
			}
			else if (minDist == backDist) {
				data.normal = glm::vec3(0.0f, 0.0f, 1.0f);
				data.hitpos = glm::vec3(posB.x, posB.y, AMax.z + sizeB.z * 0.5f);
			}
		}

		return data;
	}

	Collision::hitResult Collision::AABBvsPoint(const glm::vec3& posA, const glm::vec3& sizeA, const glm::vec3& point){
			hitResult data;

			glm::vec3 AMin = posA - sizeA;
			glm::vec3 AMax = posA + sizeA;

			data.isHit = false;
			data.hitpos = glm::vec3(0.0f);
			data.normal = glm::vec3(0.0f);
			data.distance = 0.0f;

			// Check if the point is inside the AABB
			if (point.x >= AMin.x && point.x <= AMax.x &&
				point.y >= AMin.y && point.y <= AMax.y &&
				point.z >= AMin.z && point.z <= AMax.z)
			{
				data.isHit = true;
				// Determine the closest face and push the point fully outside
				float leftDist = abs(point.x - AMin.x);
				float rightDist = abs(point.x - AMax.x);
				float bottomDist = abs(point.y - AMin.y);
				float topDist = abs(point.y - AMax.y);
				float frontDist = abs(point.z - AMin.z);
				float backDist = abs(point.z - AMax.z);
				// Find the minimum distance
				float minDist = std::min({ leftDist, rightDist, bottomDist, topDist, frontDist, backDist });
				if (minDist == leftDist) {
					data.normal = glm::vec3(-1.0f, 0.0f, 0.0f);
					data.hitpos = glm::vec3(AMin.x, point.y, point.z);
				}
				else if (minDist == rightDist) {
					data.normal = glm::vec3(1.0f, 0.0f, 0.0f);
					data.hitpos = glm::vec3(AMax.x, point.y, point.z);
				}
				else if (minDist == bottomDist) {
					data.normal = glm::vec3(0.0f, -1.0f, 0.0f);
					data.hitpos = glm::vec3(point.x, AMin.y, point.z);
				}
				else if (minDist == topDist) {
					data.normal = glm::vec3(0.0f, 1.0f, 0.0f);
					data.hitpos = glm::vec3(point.x, AMax.y, point.z);
				}
				else if (minDist == frontDist) {
					data.normal = glm::vec3(0.0f, 0.0f, -1.0f);
					data.hitpos = glm::vec3(point.x, point.y, AMin.z);
				}
				else if (minDist == backDist) {
					data.normal = glm::vec3(0.0f, 0.0f, 1.0f);
					data.hitpos = glm::vec3(point.x, point.y, AMax.z);
				}
			}
			// else no collision
			if (data.isHit) data.depth = glm::distance(data.hitpos, point);

			return data;
	}

	Collision::hitResult Collision::AABBvsSphere(const glm::vec3 posB, const glm::vec3 scaleB, const glm::vec3 pointS, const float radius){
		hitResult newResult;
		newResult.isHit = false;

		glm::vec3 AMin = posB - scaleB;
		glm::vec3 AMax = posB + scaleB;

		glm::vec3 p = glm::clamp(pointS, AMin, AMax);

		glm::vec3 v = p - pointS;
		float distanceSquared = glm::dot(v, v);

		if (distanceSquared < (radius * radius)) {
			newResult.isHit = true;
			newResult.distance = sqrt(distanceSquared);
			newResult.normal = (newResult.distance > 0) ? v / newResult.distance : glm::vec3(0, 1, 0);
			newResult.depth = radius - newResult.distance;
		}

		return newResult;
	}

	Collision::hitResult Collision::SpherevsSphere(const glm::vec3& P1, const glm::vec3& P2, float R1, float R2){
		hitResult data;

		// logic 
		// find distance of two points
		float distance = glm::distance(P1, P2);

		// collision is made
		data.isHit = false;
		if ((R1 + R2) >= distance){
			data.isHit = true;
			//data.lastHit = 
		}

		return data;
	}

	bool Collision::SphereVsPoint(glm::vec3 spherePoint, float radius, glm::vec3 point){
		// distance between two points
		float distance = glm::distance(spherePoint, point);

		return distance < radius;
	}

}