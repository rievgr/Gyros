#pragma once

#include "Gyros/Entity/EntitySerializer.h"

namespace Gyros {

	inline constexpr unsigned int OUTLINE_FLAG = 1;
	inline constexpr unsigned int NO_CAST_SHADOW_FLAG = 2;

	struct FlagsComponent {
		uint64_t flags;
	};

	class FlagsComponentSerializer : public IComponentSerializer {
	private:
		std::string m_serializableType = "Flags";
	public:
		const std::string& GetSerializableType() const override {
			return m_serializableType;
		}

		void Serialize(const EntityRegistry& ecs, EntityID entityID, const AssetManager& assetManager, json::jobject& componentDataOutput) const override {
			const FlagsComponent& component = ecs.GetComponent<FlagsComponent>(entityID);
			componentDataOutput["flags"] = std::to_string(component.flags);
		}

		void Deserialize(EntityRegistry& ecs, EntityID entityID, const AssetManager& assetManager, const json::jobject& componentDataInput) const override {
			uint64_t flags = stoull((std::string)componentDataInput["flags"]);
			ecs.AddComponent<FlagsComponent>(entityID, FlagsComponent{flags});
		}
	};

}