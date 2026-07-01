#pragma once
#include "math.hpp"
#include <vector>

namespace physics {

	struct Particle {
		Vec position;
		Vec velocity;
		Vec acceleration;
		float mass;
	};

	struct Particles {  // "particles" are point particle abstractions with no intrinsic radii
		std::vector<Vec> positions;
		std::vector<Vec> velocities;
		std::vector<Vec> accelerations;
		std::vector<float> masses;
		std::size_t count = 0;
		void resize(std::size_t i, float mass);
		void reserve(std::size_t i);
		void append(Particles const& other);
		void append(Particle const& other);
	};

	void setGravity(Particle& particle, Vec const& gravity);

	void setGravity(Particles& particles, Vec const& gravity);

	void updateParticle(Particle& particle, float dt = 0.01f);

	void updateParticles(Particles& particles, float dt = 0.01f);

	void applyForce(Particles& particles, Vec const& force);

}