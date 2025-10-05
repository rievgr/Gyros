#include "Gyros/UUID.h"
#include "Gyros/common.h"
#include <random>

namespace Gyros {

	UUID::UUID() {
		static std::mt19937_64 s_Engine(std::random_device{}());
		static std::uniform_int_distribution<uint64_t> s_UniformDistribution;

		m_UUID = s_UniformDistribution(s_Engine);
	}
}