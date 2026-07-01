#include "math.hpp" 
#include "particles.hpp"
#include "aabb.hpp"
#include "material_type.hpp"

namespace physics {

	enum class RigidBodyType {
		AABB, //aabb, no rotation but collision
		CIRCLE, //circle, yes rotational axis
		REGULAR, //regular polygon
		POLYGON  //general convex polygon
	};

	struct RigidBodyAABB {
		Particle centreOfMass;
		Vec halfExtents;
		RigidBodyType constexpr static rigidBodyType = RigidBodyType::AABB;
		MaterialType materialType;

		float mass;
		float friction;
	};

	struct RigidBodyCircle {
		Particle centreOfMass;

		RigidBodyType constexpr static rigidBodyType = RigidBodyType::CIRCLE;

		float angle;
		float angularVelocity;
		float angularAcceleration;

		float mass;
		float momentOfInertia;
		float inverseMass;
		float inverseMomentOfInertia;

		float radius;

		float restitution;
		float friction;
	};

	struct RigidBodyRegular {
		RigidBodyType constexpr static rigidBodyType = RigidBodyType::POLYGON;
		Particle centreOfMass;

		float angle;
		float angularVelocity;
		float angularAcceleration;

		float mass;
		float momentOfInertia;
		float inverseMass;
		float inverseMomentOfInertia;

		std::size_t sidesCount;
		float radius;

		float restitution;
		float friction;
	};

	struct RigidBodyPolygon {
		RigidBodyType constexpr static rigidBodyType = RigidBodyType::REGULAR;
		Particle centreOfMass;

		float angle;
		float angularVelocity;
		float angularAcceleration;

		float mass;
		float momentOfInertia;
		float inverseMass;
		float inverseMomentOfInertia;

		std::size_t sidesCount;
		float radius;

		float restitution;
		float friction;
	};

	struct RigidBodyAABBStatic {
		Particle centreOfMass;
		Vec halfExtents;
		RigidBodyType constexpr static rigidBodyType = RigidBodyType::AABB;
		MaterialType materialType;

		float mass;
		float friction;
	};

	struct RigidBodyCircleStatic {
		Particle centreOfMass;

		RigidBodyType constexpr static rigidBodyType = RigidBodyType::CIRCLE;

		float angle;
		float angularVelocity;
		float angularAcceleration;

		float mass;
		float momentOfInertia;
		float inverseMass;
		float inverseMomentOfInertia;

		float radius;

		float restitution;
		float friction;
	};

	struct RigidBodyRegularStatic {
		RigidBodyType constexpr static rigidBodyType = RigidBodyType::POLYGON;
		Particle centreOfMass;

		float angle;
		float angularVelocity;
		float angularAcceleration;

		float mass;
		float momentOfInertia;
		float inverseMass;
		float inverseMomentOfInertia;

		std::size_t sidesCount;
		float radius;

		float restitution;
		float friction;
	};

	struct RigidBodyPolygonStatic {
		RigidBodyType constexpr static rigidBodyType = RigidBodyType::REGULAR;
		Particle centreOfMass;

		float angle;
		float angularVelocity;
		float angularAcceleration;

		float mass;
		float momentOfInertia;
		float inverseMass;
		float inverseMomentOfInertia;

		std::size_t sidesCount;
		float radius;

		float restitution;
		float friction;
	};

	namespace rigidbody_manager {
		RigidBodyAABB initRigidAABB(Vec const& centre, Vec const& extents) {

		}
	}
}