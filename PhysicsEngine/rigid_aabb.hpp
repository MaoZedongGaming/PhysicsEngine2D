#include "aabb.hpp"
#include "particles.hpp"

namespace physics {
	struct RigidAABB {
		AABB aabb;
		Particles centre;
		RigidAABB();
		RigidAABB(Vec const& centrePos, float mass);
		void updateBounds();
	};

	void resolveRigidAABBCollision(RigidAABB& raabb0, RigidAABB& rabba1);

	void updateRigidAABB(RigidAABB& raabb, float dt = 0.01f);
}