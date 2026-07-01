#include "particles.hpp"

namespace physics {
	void Particles::resize(std::size_t i, float mass) {
		positions.resize(i);
		velocities.resize(i);
		accelerations.resize(i);
		masses.resize(i, mass);
		count = i;
	}

	void Particles::reserve(std::size_t i) {
		positions.reserve(i);
		velocities.reserve(i);
		accelerations.reserve(i);
		masses.reserve(i);
	}

	void setGravity(Particle& particle, Vec const& gravity) {
		particle.acceleration = gravity;
	}

	void setGravity(Particles& particles, Vec const& gravity) {
		for (std::size_t i = 0; i < particles.count; ++i)
			particles.accelerations[i] = gravity;
	}

	void Particles::append(Particles const& other) {
		positions.insert(positions.end(), other.positions.begin(), other.positions.end());
		velocities.insert(velocities.end(), other.velocities.begin(), other.velocities.end());
		accelerations.insert(accelerations.end(), other.accelerations.begin(), other.accelerations.end());
		masses.insert(masses.end(), other.masses.begin(), other.masses.end());
		count += other.count;
	}

	void Particles::append(Particle const& other) {
		positions.push_back(other.position);
		velocities.push_back(other.velocity);
		accelerations.push_back(other.acceleration);
		masses.push_back(other.mass);
		++count;
	}

	void updateParticle(Particle& particles, float dt) {
		particles.velocity += dt * particles.acceleration;
		particles.position += dt * particles.velocity;
	}

	void updateParticles(Particles& particles, float dt) {
		for (std::size_t i = 0; i < particles.count; ++i) {
			particles.velocities[i] += dt * particles.accelerations[i];
			particles.positions[i] += dt * particles.velocities[i];
		}
	}

	void applyForce(Particles& particles, Vec const& force) {
		for (std::size_t i = 0; i < particles.count; ++i)
			particles.accelerations[i] += force / particles.masses[i];
	}
}