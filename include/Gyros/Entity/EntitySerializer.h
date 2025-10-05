#pragma once

#include "Gyros/Entity/ECS.h"
#include "Gyros/Asset/Asset.h"
#include <json.h>

namespace Gyros {

	class IComponentSerializer {
	public:
		virtual const std::string& GetSerializableType() const = 0;

		virtual void Serialize(const EntityRegistry& ecs, EntityID entityID, const AssetManager& assetManager, json::jobject& componentDataOutput) const = 0;
		virtual void Deserialize(EntityRegistry& ecs, EntityID entityID, const AssetManager& assetManager, const json::jobject& componentDataInput) const = 0;
	};

	class ComponentSerializers {
	private:
		std::unordered_map<ComponentType, UniqueRef<IComponentSerializer>> m_serializers;
		std::unordered_map<std::string, ComponentType> m_serializableTypes;
	public:
		bool HasSerializer(ComponentType type) {
			return m_serializers.contains(type);
		}

		void RegisterSerializer(ComponentType type, UniqueRef<IComponentSerializer> serializer) {
			if (m_serializers.contains(type)) {
				m_serializableTypes.erase(m_serializers.at(type)->GetSerializableType());
				m_serializers.erase(type);
			}

			THROW_IF_MESSAGE(m_serializableTypes.contains(serializer->GetSerializableType()), "Serializable type clash {} (with {})", type.name(), m_serializableTypes.at(serializer->GetSerializableType()).name());
			m_serializableTypes.insert(std::make_pair(serializer->GetSerializableType(), type));
			m_serializers.insert(std::make_pair(type, std::move(serializer)));
		}

		IComponentSerializer& GetComponentSerializer(AssetType type) {
			THROW_IFN(HasSerializer(type));
			return *m_serializers.at(type);
		}

		AssetType DeserializeType(const std::string& serializableType) {
			THROW_IFN(m_serializableTypes.contains(serializableType));
			return m_serializableTypes.at(serializableType);
		}
	};

	void SerializeECS(EntityRegistry& ecs, ComponentSerializers& serializers, AssetManager& assetManager, json::jobject& output);
	void DeserializeECS(EntityRegistry& ecs, ComponentSerializers& serializers, AssetManager& assetManager, const json::jobject& input);
}