#include "Gyros/Entity/EntitySerializer.h"

namespace Gyros {

	void SerializeECS(EntityRegistry& ecs, ComponentSerializers& serializers, AssetManager& assetManager, json::jobject& output) {
		for (const auto& [entity, unused] : ecs.GetReferenceCounter()) {
			json::jobject entityOutput;
			if (ecs.GetHierarchy().GetParent(entity) != INVALID_ENTITY)
				entityOutput["parent"] = std::to_string(ecs.GetHierarchy().GetParent(entity));

			json::jobject componentsObject;
			for (const auto& [type, pool] : ecs) {
				if (!pool->Contains(entity))
					continue;

				json::jobject componentObject;
				IComponentSerializer& serializer = serializers.GetComponentSerializer(type);
				serializer.Serialize(ecs, entity, assetManager, componentObject);

				componentsObject[serializer.GetSerializableType()] = componentObject;
			}

			entityOutput["components"] = componentsObject;
			output[std::to_string(entity)] = entityOutput;
		}
	}

	void DeserializeECS(EntityRegistry& ecs, ComponentSerializers& serializers, AssetManager& assetManager, const json::jobject& input) {
		for (const std::string& rawEntityID : input.list_keys()) {
			json::jobject entityInput = input[rawEntityID];
			EntityID entity = stoull(rawEntityID);

			if (entityInput.has_key("parent")) {
				EntityID parent = stoull(entityInput["parent"].as_string());
				ecs.GetHierarchy().SetParent(entity, parent);
			}

			json::jobject componentsObject = entityInput["components"].as_object();
			for (const std::string& rawComponentType : componentsObject.list_keys()) {
				json::jobject componentObject = componentsObject[rawComponentType];

				ComponentType type = serializers.DeserializeType(rawComponentType);
				IComponentSerializer& serializer = serializers.GetComponentSerializer(type);

				serializer.Deserialize(ecs, entity, assetManager, componentObject);
			}
		}
	}
	
}