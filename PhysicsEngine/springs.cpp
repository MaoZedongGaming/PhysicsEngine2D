#include "springs.hpp"

namespace physics {

	void Springs::reserve(std::size_t i) {
		from.reserve(i);
		to.reserve(i);
		stiffnesses.reserve(i);
		lengths.reserve(i);
	}

	void Springs::resize(std::size_t i, float k, float l0) {
		from.resize(i, 0);
		to.resize(i, 0);
		stiffnesses.resize(i, k);
		lengths.resize(i, l0);
		count = i;
	}

}