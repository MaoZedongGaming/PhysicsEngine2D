#include "physics_world.hpp"

namespace physics {
	void PhysicsWorld::push_back(SoftBody const& body) {
		softbodyIndexBounds.bounds.push_back(body.bounds);
		softbodyIndexBounds.particlesStartIndices.push_back(particles.count);
		softbodyIndexBounds.particlesEndIndices.push_back(body.particles.count + particles.count);
		softbodyIndexBounds.springsStartIndices.push_back(springs.count);
		softbodyIndexBounds.springsEndIndices.push_back(body.springs.count + springs.count);
		++softbodyIndexBounds.count;
		std::size_t offset = particles.count;

		particles.append(body.particles);
		for (std::size_t i = 0; i < body.springs.count; ++i) {
			springs.from.push_back(body.springs.from[i] + offset);
			springs.to.push_back(body.springs.to[i] + offset);
			springs.stiffnesses.push_back(body.springs.stiffnesses[i]);
			springs.lengths.push_back(body.springs.lengths[i]);
			++springs.count;
		}
	}

	void PhysicsWorld::push_back(AABB const& aabb) {
		aabbs.push_back(aabb);
	}

	void worldResolveSprings(PhysicsWorld& world) {
		for (std::size_t i = 0; i < world.springs.count; ++i) {
			std::size_t& fromIndex = world.springs.from[i];
			std::size_t& toIndex = world.springs.to[i];
			Vec displacement = world.particles.positions[fromIndex] - world.particles.positions[toIndex];
			float currentLength = displacement.lengthf();
			Vec force = -world.springs.stiffnesses[i] * (currentLength - world.springs.lengths[i]) * displacement / currentLength;
			world.particles.accelerations[fromIndex] += force / world.particles.masses[fromIndex];
			world.particles.accelerations[toIndex] -= force / world.particles.masses[toIndex];
		}
	}

	void resolveSpringsBreak(PhysicsWorld& world) {
		for (std::size_t i = world.springs.count - 1; i > 0; i--) {
			std::size_t& fromIndex = world.springs.from[i];
			std::size_t& toIndex = world.springs.to[i];
			Vec displacement = world.particles.positions[fromIndex] - world.particles.positions[toIndex];
			float currentLength = displacement.lengthf();
			int cond = (int)(currentLength > 1.5f * world.springs.lengths[i]);
			int diffFrom = (world.springs.from[i] ^ world.springs.from[world.springs.count - 1]) & -cond;
			int diffTo = (world.springs.to[i] ^ world.springs.to[world.springs.count - 1]) & -cond;
			world.springs.from[i] ^= diffFrom;
			world.springs.from[world.springs.count - 1] ^= diffFrom;
			world.springs.to[i] ^= diffTo;
			world.springs.to[world.springs.count - 1] ^= diffTo;
			world.springs.count -= cond;
		}
	}

	void worldResolveSoftBodyCollision(PhysicsWorld& world) {
		float repulsionStrength = 400.0f;
		float minDist = 5.0f;
		for (std::size_t i = 0; i < world.softbodyIndexBounds.count; ++i) {
			for (std::size_t j = i + 1; j < world.softbodyIndexBounds.count; ++j) {
				for (std::size_t a = world.softbodyIndexBounds.particlesStartIndices[i]; a < world.softbodyIndexBounds.particlesEndIndices[i]; ++a) {
					for (std::size_t b = world.softbodyIndexBounds.particlesStartIndices[j]; b < world.softbodyIndexBounds.particlesEndIndices[j]; ++b) {
						Vec delta = world.particles.positions[a] - world.particles.positions[b];
						float dist = delta.lengthf();

						if (dist > minDist || dist < 0.001f)
							continue;
						// Repulsion force (like a temporary spring)
						Vec direction = delta / dist;
						float overlap = minDist - dist;
						Vec force = direction * (repulsionStrength * overlap);

						// Apply to both bodies (Newton's 3rd)
						world.particles.accelerations[a] += force / world.particles.masses[a];
						world.particles.accelerations[b] -= force / world.particles.masses[b];
					}
				}
			}
		}
	}

	void updateWorld(PhysicsWorld& world, float dt) {
		const static Vec gravity({ 0, -9.81f });
		setGravity(world.particles, gravity);

		for (std::size_t i = 0; i < world.aabbs.size(); ++i)
			resolveParticlesAABBCollision(world.particles, world.aabbs[i]);

		worldResolveSprings(world);

		worldResolveSoftBodyCollision(world);

		updateParticles(world.particles, dt);

		//resolveSpringsBreak(world);
	}
}