#pragma once
#include "math.hpp"

namespace physics {
	struct AABB {
		Vec min, max;
		float restitution = 0;
		Vec::value_type x() const;
		Vec::value_type y() const;
		Vec::value_type z() const;
		Vec::value_type w() const;
		Vec::value_type h() const;
		Vec::value_type d() const;
		bool contains(Vec const& point) const;
		bool contains(AABB const& other) const;
		bool overlaps(AABB const& other) const;
	};
}