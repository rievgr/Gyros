#pragma once

#include "Gyros/Render/Model/Geometry.h"
#include "Gyros/Render/Model/Material.h"
#include "Gyros/Entity/EntitySerializer.h"
#include <vector>
#include <utility>

namespace Gyros {

	struct ModelComponent {
		Ref<Geometry> geometry;
		std::vector<std::pair<unsigned int, Ref<Material>>> materials;
	};

	class ModelComponentSerializer : public IComponentSerializer {
	private:
		std::string m_serializableType = "Model";
	public:
		const std::string& GetSerializableType() const override {
			return m_serializableType;
		}

		void Serialize(const EntityRegistry& ecs, EntityID entityID, const AssetManager& assetManager, json::jobject& componentDataOutput) const override {
			const ModelComponent& component = ecs.GetComponent<ModelComponent>(entityID);
			componentDataOutput["geometry"] = std::to_string(component.geometry->GetAssetHandle());
			
			json::jobject materialsObject;
			for (const auto& [index, material] : component.materials) {
				materialsObject[std::to_string(index)] = std::to_string(material->GetAssetHandle());
			}

			componentDataOutput["materials"] = materialsObject;
		}

		void Deserialize(EntityRegistry& ecs, EntityID entityID, const AssetManager& assetManager, const json::jobject& componentDataInput) const override {
			ModelComponent component;

			AssetHandle geometryHandle = stoull(componentDataInput["geometry"].as_string());
			component.geometry = assetManager.Get<Geometry>(geometryHandle);

			for (const std::string& rawIndex : componentDataInput["materials"].as_object().list_keys()) {
				AssetHandle materialHandle = stoull(componentDataInput["materials"].as_object()[rawIndex].as_string());
				component.materials.push_back(std::make_pair(stoul(rawIndex), assetManager.Get<Material>(materialHandle)));
			}

			ecs.AddComponent<ModelComponent>(entityID, component);
		}
	};
}