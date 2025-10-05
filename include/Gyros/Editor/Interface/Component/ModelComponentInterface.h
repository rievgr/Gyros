#pragma once

#include "Gyros/Entity/Component/ModelComponent.h"
#include "Gyros/Editor/EditorLayer.h"
#include <imgui_stdlib.h>

namespace Gyros {

	class ModelComponentInterface : public ComponentInterface {
	public:
		ModelComponentInterface() : ComponentInterface("Model", true) {}

		const std::string& GetDisplayName() const {
			return m_displayName;
		}

		void ShowEditor(EntityID entity, EditorLayer& layer) const override {
			ModelComponent& component = layer.GetContext()->GetECS()->GetComponent<ModelComponent>(entity);
			
			if (ImGui::BeginTable("modelcomponent_table", 2)) {
				ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthFixed);
				ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthStretch);

				ImGui::TableNextRow();
				ImGui::TableSetColumnIndex(0);

				ImGui::Text("Geometry");
				ImGui::TableNextColumn();

				std::string geometryHandle = std::to_string(component.geometry->GetAssetHandle());
				ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
				ImGui::InputText("##geometry_field", &geometryHandle, ImGuiInputTextFlags_EnterReturnsTrue);

				ImGui::TableNextRow();
				ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));
				ImGui::TableNextColumn();
				ImGui::Separator();
				ImGui::TableNextColumn();
				ImGui::Separator();
				ImGui::PopStyleVar();

				for (const auto& [index, material] : component.materials) {
					ImGui::PushID(index);
					
					ImGui::TableNextRow();
					ImGui::TableSetColumnIndex(0);

					ImGui::Text(std::format("Material #{}", index).c_str());
					ImGui::TableNextColumn();

					std::string materialHandle = std::to_string(material->GetAssetHandle());
					ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
					ImGui::InputText("##material_field", &materialHandle, ImGuiInputTextFlags_EnterReturnsTrue);
					
					ImGui::PopID();
				}
				
				ImGui::EndTable();
			}
		}
	};

}