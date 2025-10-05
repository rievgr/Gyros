#pragma once

#include "Gyros/Editor/Interface/ModelInterface.h"
#include "Gyros/Entity/Component/ModelComponent.h"
#include <imgui.h>
#include <imgui_stdlib.h>
#include "Gyros/FileUtil.h"

namespace Gyros {

	void ModelInterface::UpdateImporter(EditorLayer& layer) const {
		if (ImGui::BeginPopupModal("model_importer", nullptr, ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) {
			ImGui::Text("Select model file (.obj, .fbx...) to import.");

			ImGui::InputText("File", &m_filePath);
			ImGui::SameLine();

			if (ImGui::Button("...##file_picker_button")) {
				std::optional<std::filesystem::path> filePath = OpenFile("Model File\0");
				if (filePath.has_value())
					m_filePath = filePath.value().string();
			}

			ImGui::BeginDisabled();
			ImGui::Checkbox("Load Materials (Work in progress)", &m_loadMaterials);
			ImGui::EndDisabled();

			ImGui::Checkbox("Create entity", &m_createEntity);

			ImGui::Separator();

			ImGui::BeginDisabled(!m_hasName);
			ImGui::InputText("Asset Name", &m_assetName);
			ImGui::EndDisabled();

			ImGui::SameLine();
			ImGui::Checkbox("##nameprovided", &m_hasName);

			if (ImGui::Button("Cancel")) {
				ImGui::CloseCurrentPopup();
				ImGui::EndPopup();
				return;
			}

			if (ImGui::Button("Import")) {
				try {
					Ref<Geometry> geometry;
					if (m_hasName) {
						geometry = layer.GetContext()->GetAssetManager()->LoadNamed<Geometry>(m_assetName, std::filesystem::path(m_filePath), m_loadMaterials);
					} else {
						geometry = layer.GetContext()->GetAssetManager()->Load<Geometry>(std::filesystem::path(m_filePath), m_loadMaterials);
					}

					if (m_createEntity) {
						ModelComponent component;
						component.geometry = geometry;

						Ref<Material> material = MakeRef<Material>(AssetHandle());
						material->SetProperty(PBR_BASE_COLOR, glm::vec3(1, 1, 1));
						material->SetProperty(PBR_METALLIC, 0.5f);
						material->SetProperty(PBR_ROUGHNESS, 0.5f);
						material->SetProperty(PBR_AMBIENT_OCCLUSION, 0.0f);

						for (int i = 0; i < component.geometry->vertexContainers.size(); i++)
							component.materials.push_back(std::make_pair(i, material));

						layer.GetContext()->GetAssetManager()->Load<Material>(material);
						layer.GetContext()->GetECS()->AddComponent<ModelComponent>(EntityID(), component);
					}

					ImGui::CloseCurrentPopup();
				} catch (const std::runtime_error& error) {
					m_lastErrorMessage = error.what();
					ImGui::OpenPopup("model_importer_error_message");
				}
			}

			if (ImGui::BeginPopupModal("model_importer_error_message", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) {
				ImGui::TextColored(ImVec4(1, 1, 0.6, 1), m_lastErrorMessage.c_str());
				if (ImGui::Button("Close"))
					ImGui::CloseCurrentPopup();
				ImGui::EndPopup();
			}

			ImGui::EndPopup();
		}
	}

	void ModelInterface::OpenImporter(EditorLayer& layer) const {
		ImGui::OpenPopup("model_importer");
	}

	void ModelInterface::ShowDisplay(AssetHandle handle, EditorLayer& layer) const {
		GeometryLoader& loader = static_cast<GeometryLoader&>(layer.GetContext()->GetAssetManager()->GetAssetLoader(handle));
		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(1);
		ImGui::Text("  File path  ");
		ImGui::TableNextColumn();

		std::string filePathDisplay = loader.filePath.string();
		ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
		ImGui::InputText("##file_path_display", &filePathDisplay, ImGuiInputTextFlags_ReadOnly);

		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(1);
		ImGui::Text("  Submodels  ");
		ImGui::TableNextColumn();

		std::string submodelsDisplay = std::to_string(layer.GetContext()->GetAssetManager()->Get<Geometry>(handle)->vertexContainers.size());
		ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
		ImGui::InputText("##submodels_display", &submodelsDisplay, ImGuiInputTextFlags_ReadOnly);
	}
}