#pragma once
#include "aabb.hpp"
#include "particles.hpp"
#include "springs.hpp"
#include "softbody.hpp"
#include <vector>

namespace physics {
	struct PhysicsWorld {
		using RenderParticles = Particles;
		struct SoftBodyIndexBounds {
			std::vector<std::size_t> particlesStartIndices;
			std::vector<std::size_t> particlesEndIndices;
			std::vector<std::size_t> springsStartIndices;
			std::vector<std::size_t> springsEndIndices;
			std::vector<AABB> bounds;
			std::size_t count = 0;
		};
		SoftBodyIndexBounds softbodyIndexBounds;
		Particles particles;  // every particle in the world ever
		RenderParticles freeParticles;  // free particles that need individual culling
		Springs springs;
		std::vector<AABB> aabbs;
		void push_back(SoftBody const& body);
		void push_back(AABB const& aabb);
	};

	void updateWorld(PhysicsWorld& world, float dt = 0.01f);

	void worldResolveSprings(PhysicsWorld& world);

	void worldResolveSoftBodyCollision(PhysicsWorld& world);

}