#include "aabb.hpp"
#include "math.h"

namespace physics {
	Vec::value_type AABB::x() const {
		return min[0];
	}
	Vec::value_type AABB::y() const {
		return min[1];
	}
	Vec::value_type AABB::z() const {
		return min[2];
	}
	Vec::value_type AABB::w() const {
		return abs(max[0] - min[0]);
	}
	Vec::value_type AABB::h() const {
		return abs(max[1] - min[1]);
	}
	Vec::value_type AABB::d() const {
		return abs(max[2] - min[2]);
	}
	bool AABB::contains(Vec const& point) const {
		return (min.x() <= point.x() && min.y() <= point.y() && max.x() >= point.x() && max.y() >= point.y());
	}
	bool AABB::contains(AABB const& other) const {
		return (min.x() <= other.min.x() && min.y() <= other.min.y() && max.x() >= other.max.x() && max.y() >= other.max.y());
	}
	bool AABB::overlaps(AABB const& other) const {
		return (min.x() < other.max.x() && max.x() > other.min.x() && min.y() < other.max.y() && max.y() > other.min.y());
	}
}