#pragma once

#include "Gyros/Editor/Interface/MaterialInterface.h"
#include <glm/gtc/type_ptr.hpp>
#include <imgui_stdlib.h>

namespace Gyros {

	void ShowPropertyEditor(const std::string& propertyKey, float& property) {
		ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
		ImGui::DragFloat(std::format("##{}", propertyKey).c_str(), &property, 0.0f);
	}

	void ShowPropertyEditor(const std::string& propertyKey, glm::vec2& property) {
		ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
		ImGui::DragFloat2(std::format("##{}", propertyKey).c_str(), glm::value_ptr(property), 0.0f);
	}

	void ShowPropertyEditor(const std::string& propertyKey, glm::vec3& property) {
		ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
		ImGui::ColorPicker3(std::format("##{}", propertyKey).c_str(), glm::value_ptr(property), ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_NoSmallPreview | ImGuiColorEditFlags_NoSidePreview);
	}

	void ShowPropertyEditor(const std::string& propertyKey, glm::vec4& property) {
		ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
		ImGui::ColorPicker4(std::format("##{}", propertyKey).c_str(), glm::value_ptr(property), ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_NoSmallPreview | ImGuiColorEditFlags_NoSidePreview);
	}

	void ShowPropertyEditor(const std::string& propertyKey, Ref<Texture2D> property) {
		std::string textureHandle = property == nullptr ? "" : std::to_string(property->GetAssetHandle());
		ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
		ImGui::InputText(std::format("##{}", propertyKey).c_str(), &textureHandle, ImGuiInputTextFlags_EnterReturnsTrue);

		//TODO actually fking change the thing
	}

	void MaterialInterface::ShowDisplay(AssetHandle handle, EditorLayer& layer) const {
		if (m_activeEditors.contains(handle)) {

			if (ImGui::Begin(std::format("Material Editor##{}", (uint64_t)handle).c_str(), nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar)) {
				if (ImGui::BeginTable("asset_registry_table", 3, ImGuiTableFlags_BordersInnerV)) {
					ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthFixed);
					ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthFixed);
					ImGui::TableSetupColumn(nullptr, ImGuiTableColumnFlags_WidthStretch);

					ImGui::PushID(handle);
					for (auto& [propertyKey, property] : *layer.GetContext()->GetAssetManager()->Get<Material>(handle)) {
						ImGui::TableNextRow();
						ImGui::TableSetColumnIndex(0);

						if (ImGui::BeginCombo(std::format("##type_{}", propertyKey).c_str(), "Preview value")) {
							if (ImGui::Selectable("Number")) {
								property = 0.0f;
							}

							if (ImGui::Selectable("Color RGB")) {
								property = glm::vec3(0, 0, 0);
							}

							if (ImGui::Selectable("Color RGBA")) {
								property = glm::vec4(0, 0, 0, 0);
							}

							if (ImGui::Selectable("Texture")) {
								property = m_defaultTexture;
							}

							ImGui::EndCombo();
						}

						ImGui::TableNextColumn();
						ImGui::Text(propertyKey.c_str());

						ImGui::TableNextColumn();

						std::visit([&](auto&& args) { ShowPropertyEditor(propertyKey, args); }, property);

						ImGui::TableNextRow();
						ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0, 0));
						ImGui::TableNextColumn();
						ImGui::Separator();
						ImGui::TableNextColumn();
						ImGui::Separator();
						ImGui::PopStyleVar();
					}

					ImGui::PopID();
					ImGui::EndTable();
				}

				if (ImGui::Button("Close")) {
					m_activeEditors.erase(handle);
				}
			}
			ImGui::End();
		}

		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(1);
		ImGui::Text("Editor");
		ImGui::TableNextColumn();

		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(2);
		ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
		
		if (ImGui::Button("Open material editor")) {
			m_activeEditors.insert(handle);
		}
	}
	
}