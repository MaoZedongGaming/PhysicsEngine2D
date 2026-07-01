#pragma once
#include <vector>
#include <algorithm>
#include "AABB.hpp"
#include "particles.hpp"
#include "springs.hpp"
#include "math.hpp"

namespace physics {
	enum class Connection {
		UNDEFINED,
		RING,
		WHEEL,
		GRID,
		CRISS_CROSS
	};

	struct SoftBody {
		Particles particles;
		Springs springs;
		AABB bounds;
		Connection connectionType = Connection::UNDEFINED;

		void applyGravity(Vec const& gravity);
	};

	namespace softbody_manager {

		void initGrid(SoftBody& body, Vec const& centre, float mass, float k, float l0, int sideLength);

		void initCrissCross(SoftBody& body, Vec const& centre, float mass, float k, float l0, int sideLength);

		void initRing(SoftBody& body, Vec const& centre, float mass, float k, float radius, std::size_t particleCount);

		void initWheel(SoftBody& body, Vec const& centre, float mass, float k, float radius, std::size_t particleCount);

	}

	void updateSoftBodyBounds(SoftBody& sb);

	void updateSoftBody(SoftBody& sb, float dt = 0.01f);

	void resolveSoftBodyCollision(SoftBody& a, SoftBody& b);

	void resolveParticlesAABBCollision(Particles& particles, AABB const& aabb);

}