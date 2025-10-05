#pragma once

#include "Gyros/Entity/EntitySerializer.h"
#include "Gyros/Transformation.h"
#include <glm/gtc/type_ptr.hpp>

namespace Gyros {

	struct TransformationComponent {
		Transformation transformation;
	};

	class TransformationComponentSerializer : public IComponentSerializer {
	private:
		std::string m_serializableType = "Transformation";
	public:
		const std::string& GetSerializableType() const override {
			return m_serializableType;
		}

		void Serialize(const EntityRegistry& ecs, EntityID entityID, const AssetManager& assetManager, json::jobject& componentDataOutput) const override {
			const Transformation& transformation = ecs.GetComponent<TransformationComponent>(entityID).transformation;
			componentDataOutput["position"] = std::vector<float>{transformation.position.x,transformation.position.y,transformation.position.z};
			componentDataOutput["scale"] = std::vector<float>{ transformation.scale.x,transformation.scale.y,transformation.scale.z };
			componentDataOutput["orientation"] = std::vector<float>(glm::value_ptr(transformation.orientation), glm::value_ptr(transformation.orientation) + 9);
		}

		void Deserialize(EntityRegistry& ecs, EntityID entityID, const AssetManager& assetManager, const json::jobject& componentDataInput) const override {
			std::vector<float> position = componentDataInput["position"].as_array<float>();
			std::vector<float> scale = componentDataInput["scale"].as_array<float>();
			std::vector<float> orientation = componentDataInput["orientation"].as_array<float>();

			ecs.AddComponent<TransformationComponent>(entityID, TransformationComponent{ Transformation(glm::make_vec3(position.data()), glm::make_vec3(scale.data()), glm::make_mat3(orientation.data())) });
		}
	};

}