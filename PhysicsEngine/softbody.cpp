#include "softbody.hpp"
#include <math.h>

namespace physics {
	const float PI = 3.1415029f;

	void SoftBody::applyGravity(Vec const& gravity) {
		for (std::size_t i = 0; i < particles.count; ++i)
			particles.accelerations[i] = gravity;
	}

	namespace softbody_manager {
		void initGrid(SoftBody& body, Vec const& centre, float mass, float k, float l0, int sideLength) {
			body.connectionType = Connection::GRID;
			body.particles.resize(sideLength * sideLength, mass);
			body.springs.resize(sideLength * (sideLength - 1) * 2, k, l0);
			std::size_t i = 0;
			while (i < body.springs.count) {
				for (std::size_t y = 0; y < sideLength; ++y) {
					for (std::size_t x = 0; x < sideLength - 1; ++x) {
						body.springs.from[i] = x + sideLength * y;
						body.springs.to[i] = x + 1 + sideLength * y;
						++i;
					}
				}
				for (std::size_t x = 0; x < sideLength; ++x) {
					for (std::size_t y = 0; y < sideLength - 1; ++y) {
						body.springs.from[i] = x + sideLength * y;
						body.springs.to[i] = x + sideLength * (y + 1);
						++i;
					}
				}
			}
			for (std::size_t i = 0; i < pow(sideLength, 2); ++i) {
				body.particles.positions[i].x() = centre.x() + i % sideLength * l0;
				body.particles.positions[i].y() = centre.y() + i / sideLength * l0;
			}
		}

		void initCrissCross(SoftBody& body, Vec const& centre, float mass, float k, float l0, int sideLength) {
			body.connectionType = Connection::CRISS_CROSS;
			body.particles.resize(sideLength * sideLength, mass);
			body.springs.resize(sideLength * (sideLength - 1) * 2 + 2 * (sideLength - 1) * (sideLength - 1), k, l0);
			std::size_t i = 0;
			while (i < body.springs.count) {
				for (std::size_t y = 0; y < sideLength; ++y) {
					for (std::size_t x = 0; x < sideLength - 1; ++x) {
						body.springs.from[i] = x + sideLength * y;
						body.springs.to[i] = x + 1 + sideLength * y;
						++i;
					}
				}
				for (std::size_t x = 0; x < sideLength; ++x) {
					for (std::size_t y = 0; y < sideLength - 1; ++y) {
						body.springs.from[i] = x + sideLength * y;
						body.springs.to[i] = x + sideLength * (y + 1);
						++i;
					}
				}
				for (std::size_t y = 0; y < sideLength - 1; ++y) {
					for (std::size_t x = 0; x < sideLength - 1; ++x) {
						body.springs.from[i] = x + sideLength * y;
						body.springs.to[i] = x + 1 + sideLength * (y + 1);
						body.springs.lengths[i] = sqrtf(2) * l0;
						++i;
					}
				}
				for (std::size_t y = 0; y < sideLength - 1; ++y) {
					for (std::size_t x = 0; x < sideLength - 1; ++x) {
						body.springs.from[i] = x + sideLength * (y + 1);
						body.springs.to[i] = x + 1 + sideLength * y;
						body.springs.lengths[i] = sqrtf(2) * l0;
						++i;
					}
				}
			}
			for (std::size_t i = 0; i < pow(sideLength, 2); ++i) {
				body.particles.positions[i].x() = centre.x() + i % sideLength * l0;
				body.particles.positions[i].y() = centre.y() + i / sideLength * l0;
			}
		}

		void initRing(SoftBody& body, Vec const& centre, float mass, float k, float radius, std::size_t particleCount) {
			body.connectionType = Connection::RING;
			body.particles.resize(particleCount, mass);
			body.springs.resize(particleCount, k);
			for (std::size_t i = 0; i < particleCount; ++i) {
				body.springs.from[i] = i;
				body.springs.to[i] = (i + 1) % particleCount;
				body.springs.lengths[i] = 2 * radius * sinf(PI / particleCount); //rim chord length
			}
			for (std::size_t i = 0; i < particleCount; ++i) {
				body.particles.positions[i].x() = centre.x() + radius * cosf(2 * i * PI / particleCount);
				body.particles.positions[i].y() = centre.y() + radius * sinf(2 * i * PI / particleCount);
			}
		}


		void initWheel(SoftBody& body, Vec const& centre, float mass, float k, float radius, std::size_t particleCount) {
			body.connectionType = Connection::WHEEL;
			body.particles.resize(particleCount + 1, mass);
			body.springs.resize(2 * particleCount, k);
			for (std::size_t i = 0; i < particleCount; ++i) {
				body.springs.from[i] = 0;
				body.springs.to[i] = i + 1;
				body.springs.lengths[i] = radius; //spoke length
			}
			for (std::size_t i = 0; i < particleCount; ++i) {
				body.springs.from[i + particleCount] = i + 1;
				body.springs.to[i + particleCount] = (i + 1) % particleCount + 1;
				//body.springs.stiffnesses[i + particleCount] *= 10;
				body.springs.lengths[i + particleCount] = 2 * radius * sinf(PI / particleCount); //rim chord length
			}
			body.particles.positions[0] = centre;
			for (std::size_t i = 1; i < particleCount + 1; ++i) {
				body.particles.positions[i].x() = centre.x() + radius * cosf(2 * i * PI / particleCount);
				body.particles.positions[i].y() = centre.y() + radius * sinf(2 * i * PI / particleCount);
			}
		}
	}
	// verlet integrate: x' = x + v * dt + 0.5f * a * dt * dt; a' = force(x')/mass; v' = v + 0.5 * (a + a') * dt; 
	// hooke's law: f = -k(L-L0)

	void updateSoftBodyBounds(SoftBody& sb) {
		sb.bounds.min = sb.bounds.max = sb.particles.positions[0];
		for (std::size_t i = 1; i < sb.particles.count; ++i) {
			sb.bounds.min.x() = std::min(sb.bounds.min.x(), sb.particles.positions[i].x());
			sb.bounds.max.x() = std::max(sb.bounds.max.x(), sb.particles.positions[i].x());
			sb.bounds.min.y() = std::min(sb.bounds.min.y(), sb.particles.positions[i].y());
			sb.bounds.max.y() = std::max(sb.bounds.max.y(), sb.particles.positions[i].y());
		}
	}

	void updateSoftBody(SoftBody& sb, float dt) {

		for (std::size_t i = 0; i < sb.springs.count; ++i) {
			std::size_t fromIndex = sb.springs.from[i];
			std::size_t toIndex = sb.springs.to[i];
			Vec displacement = sb.particles.positions[fromIndex] - sb.particles.positions[toIndex];
			float currentLength = displacement.lengthf();
			Vec force = -sb.springs.stiffnesses[i] * (currentLength - sb.springs.lengths[i]) * displacement / currentLength;
			sb.particles.accelerations[fromIndex] += force / sb.particles.masses[fromIndex];
			sb.particles.accelerations[toIndex] -= force / sb.particles.masses[toIndex];
		}

		updateParticles(sb.particles, dt);

		for (std::size_t i = 0; i < sb.particles.count; ++i)
			sb.particles.velocities[i] *= 0.995f;

		updateSoftBodyBounds(sb);
	}

	void resolveSoftBodyCollision(SoftBody& a, SoftBody& b) {
		float repulsionStrength = 4000.0f;  // spring constant for collision
		float minDist = 5.0f;  // how close before repulsion
		for (std::size_t i = 0; i < a.particles.count; ++i) {
			for (std::size_t j = 0; j < b.particles.count; ++j) {
				Vec delta = a.particles.positions[i] - b.particles.positions[j];
				float dist = delta.lengthf();

				if (dist < minDist && dist > 0.001f) {
					// Repulsion force (like a temporary spring)
					Vec direction = delta / dist;
					float overlap = minDist - dist;
					Vec force = direction * (repulsionStrength * overlap);

					// Apply to both bodies (Newton's 3rd)
					a.particles.accelerations[i] += force / a.particles.masses[i];
					b.particles.accelerations[j] -= force / b.particles.masses[j];
				}
			}
		}
	}

	void resolveParticlesAABBCollision(Particles& particles, AABB const& aabb) {
		for (std::size_t i = 0; i < particles.count; ++i) {
			if (!aabb.contains(particles.positions[i]))
				continue;
			if (particles.positions[i].x() > aabb.min.x() && particles.positions[i].x() < aabb.max.x() && particles.positions[i].y() > aabb.min.y() && particles.positions[i].y() < aabb.max.y()) {
				Vec& pos = particles.positions[i];
				Vec& vel = particles.velocities[i];
				float leftDist = pos.x() - aabb.min.x();
				float rightDist = aabb.max.x() - pos.x();
				float bottomDist = pos.y() - aabb.min.y();
				float topDist = aabb.max.y() - pos.y();

				// Smallest penetration determines collision face
				float minDist = std::min(std::min(leftDist, rightDist), std::min(bottomDist, topDist));

				if (minDist == leftDist || minDist == rightDist) {
					vel.x() *= -aabb.restitution;  // Flip horizontal
					pos.x() = (minDist == leftDist) ? aabb.min.x() : aabb.max.x();  // Push out
				}
				else {
					vel.y() *= -aabb.restitution;  // Flip vertical
					pos.y() = (minDist == bottomDist) ? aabb.min.y() : aabb.max.y();  // Push out
				}
			}
		}
	}
}