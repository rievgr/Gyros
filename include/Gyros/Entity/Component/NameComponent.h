#pragma once

#include "Gyros/Entity/EntitySerializer.h"

namespace Gyros {

	struct NameComponent {
		std::string name;
	};

	class NameComponentSerializer : public IComponentSerializer {
	private:
		std::string m_serializableType = "Name";
	public:
		const std::string& GetSerializableType() const override {
			return m_serializableType;
		}

		void Serialize(const EntityRegistry& ecs, EntityID entityID, const AssetManager& assetManager, json::jobject& componentDataOutput) const override {
			const NameComponent& component = ecs.GetComponent<NameComponent>(entityID);
			componentDataOutput["name"] = component.name;
		}

		void Deserialize(EntityRegistry& ecs, EntityID entityID, const AssetManager& assetManager, const json::jobject& componentDataInput) const override {
			ecs.AddComponent<NameComponent>(entityID, NameComponent{ componentDataInput["name"].as_string() });
		}
	};

}