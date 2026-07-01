#pragma once
#include <vector>

namespace physics {
	struct Springs {
		std::vector<std::size_t> from, to;
		std::vector<float> stiffnesses;
		std::vector<float> lengths;
		std::size_t count = 0;
		void reserve(std::size_t);
		void resize(std::size_t, float k = 100.0f, float l0 = 1.0f);
	};
}