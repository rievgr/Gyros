#pragma once

#include "Gyros/Editor/Interface/EnvironmentInterface.h"
#include "Gyros/FileUtil.h"
#include <imgui.h>
#include <imgui_stdlib.h>

namespace Gyros {

	void EnvironmentInterface::UpdateImporter(EditorLayer& layer) const {
		if (ImGui::BeginPopupModal("environment_importer", nullptr, ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) {
			ImGui::Text("Select environment map equirectangular image to construct IBL maps");

			ImGui::InputText("File", &m_filePath);
			ImGui::SameLine();

			if (ImGui::Button("...##file_picker_button")) {
				std::optional<std::filesystem::path> filePath = OpenFile("Environment file (*.hdr)\0*.hdr\0");
				if (filePath.has_value())
					m_filePath = filePath.value().string();
			}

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
					if (m_hasName) {
						layer.GetContext()->GetAssetManager()->LoadNamed<Environment>(m_assetName, std::filesystem::path(m_filePath));
					} else {
						layer.GetContext()->GetAssetManager()->Load<Environment>(std::filesystem::path(m_filePath));
					}
					ImGui::CloseCurrentPopup();
				} catch (const std::runtime_error& error) {
					m_lastErrorMessage = error.what();
					ImGui::OpenPopup("environment_importer_error_message");
				}
			}

			if (ImGui::BeginPopupModal("environment_importer_error_message", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) {
				ImGui::TextColored(ImVec4(1, 1, 0.6, 1), m_lastErrorMessage.c_str());
				if (ImGui::Button("Close"))
					ImGui::CloseCurrentPopup();
				ImGui::EndPopup();
			}

			ImGui::EndPopup();
		}
	}

	void EnvironmentInterface::OpenImporter(EditorLayer& layer) const {
		ImGui::OpenPopup("environment_importer");
	}

	void EnvironmentInterface::ShowDisplay(AssetHandle handle, EditorLayer& layer) const {
		EnvironmentLoader& loader = static_cast<EnvironmentLoader&>(layer.GetContext()->GetAssetManager()->GetAssetLoader(handle));
		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(1);
		ImGui::Text("  File path  ");
		ImGui::TableNextColumn();

		std::string filePathDisplay = loader.filePath.string();
		ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
		ImGui::InputText("##file_path_display", &filePathDisplay, ImGuiInputTextFlags_ReadOnly);
	}
}