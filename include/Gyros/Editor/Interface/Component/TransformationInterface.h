#pragma once

#include "Gyros/Entity/Component/TransformationComponent.h"
#include "Gyros/Editor/EditorLayer.h"

#define GLM_ENABLE_EXPERIMENTAL

#include <glm/gtx/euler_angles.hpp>

namespace Gyros {

	class TransformationInterface : public ComponentInterface {
	public:
		TransformationInterface() : ComponentInterface("Transformation", true) {}

		const std::string& GetDisplayName() const {
			return m_displayName;
		}

		void ShowEditor(EntityID entity, EditorLayer& layer) const override {
			Transformation& transformation = layer.GetContext()->GetECS()->GetComponent<TransformationComponent>(entity).transformation;
			ImGui::DragFloat3("Position", glm::value_ptr(transformation.position));
			ImGui::DragFloat3("Scale", glm::value_ptr(transformation.scale));

			glm::vec3 eulerAngles;
			glm::extractEulerAngleXYZ(glm::mat4(transformation.orientation), eulerAngles.x, eulerAngles.y, eulerAngles.z);

			eulerAngles.x = glm::degrees(eulerAngles.x);
			eulerAngles.y = glm::degrees(eulerAngles.y);
			eulerAngles.z = glm::degrees(eulerAngles.z);

			ImGui::DragFloat3("Orientation", glm::value_ptr(eulerAngles));

			eulerAngles.x = glm::radians(eulerAngles.x);
			eulerAngles.y = glm::radians(eulerAngles.y);
			eulerAngles.z = glm::radians(eulerAngles.z);

			transformation.orientation = glm::eulerAngleXYZ(eulerAngles.x, eulerAngles.y, eulerAngles.z);
		}
	};

}