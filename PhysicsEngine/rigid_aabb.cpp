#include "rigid_aabb.hpp"

namespace physics {
	RigidAABB::RigidAABB() {
		centre.resize(1, 1.0f);
		centre.positions[0] = (aabb.min + aabb.max) * 0.5f;
	}

	RigidAABB::RigidAABB(Vec const& centrePos, float mass) {
		centre.resize(1, mass);
		centre.positions[0] = centrePos;
		Vec aabbCentre = (aabb.min + aabb.max) * 0.5f;
		aabb.min += centrePos - aabbCentre;
		aabb.max += centrePos - aabbCentre;
	}

	void RigidAABB::updateBounds() {
		Vec aabbCentre = (aabb.min + aabb.max) * 0.5f;
		aabb.min += centre.positions[0] - aabbCentre;
		aabb.max += centre.positions[0] - aabbCentre;
	}

	void resolveRigidAABBCollision(RigidAABB& raabb0, RigidAABB& raabb1) {
		if (!raabb0.aabb.overlaps(raabb1.aabb))
			return;
		//Vec& pos0 = raabb0.centre.positions[0];
		//Vec& vel0 = raabb0.centre.velocities[0];
		//Vec& pos1 = raabb1.centre.positions[0];
		//Vec& vel1 = raabb1.centre.velocities[0];
		//float leftDist = pos.x() - aabb.min.x();
		//float rightDist = aabb.max.x() - pos.x();
		//float bottomDist = pos.y() - aabb.min.y();
		//float topDist = aabb.max.y() - pos.y();

		//// Smallest penetration determines collision face
		//float minDist = std::min(std::min(leftDist, rightDist), std::min(bottomDist, topDist));

		//if (minDist == leftDist || minDist == rightDist) {
		//	vel.x() *= -aabb.restitution;  // Flip horizontal
		//	pos.x() = (minDist == leftDist) ? aabb.min.x() : aabb.max.x();  // Push out
		//}
		//else {
		//	vel.y() *= -aabb.restitution;  // Flip vertical
		//	pos.y() = (minDist == bottomDist) ? aabb.min.y() : aabb.max.y();  // Push out
		//}
	}

	void updateRigidAABB(RigidAABB& raabb, float dt) {
		updateParticles(raabb.centre, dt);
		raabb.updateBounds();
	}
}