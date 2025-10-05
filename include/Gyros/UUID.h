#pragma once

#include <stdint.h>
#include <string>

namespace Gyros {

	class UUID {
	private:
		uint64_t m_UUID;

	public:
		UUID();
		UUID(uint64_t uuid) : m_UUID(uuid) {}

		UUID(const UUID&) = default;
		UUID& operator=(const UUID&) = default;

		bool operator==(const UUID& other) const = default;
		bool operator!=(const UUID& other) const = default;

		operator uint64_t() const {
			return m_UUID;
		}
	};

	inline const UUID INVALID_UUID = UUID(0);
}

namespace std {
	
	template<>
	struct hash<Gyros::UUID> {
		size_t operator()(const Gyros::UUID& uuid) const {
			return hash<uint64_t>()((uint64_t)uuid);
		}
	};
}