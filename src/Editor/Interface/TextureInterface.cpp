#pragma once

#include "Gyros/Editor/Interface/TextureInterface.h"
#include <imgui.h>
#include <imgui_stdlib.h>

namespace Gyros {

	const std::unordered_map<RenderTargetFormat, std::string> Texture2DInterface::s_formatDisplayNames = {
		{RenderTargetFormat::RGBA_32F, "RGBA (32 Bit floating point)"},
		{RenderTargetFormat::RGB_32F, "RGB (32 Bit floating point)"},
		{RenderTargetFormat::RG_32F, "RG (32 Bit floating point)"},
		{RenderTargetFormat::R_32F, "R (32 Bit floating point)"},
		{RenderTargetFormat::RGBA_8, "RGBA (8 Bit)"},
		{RenderTargetFormat::RGB_8, "RGB (8 Bit)"},
		{RenderTargetFormat::RG_8, "RG (8 Bit)"},
		{RenderTargetFormat::R_8, "R (8 Bit)"}
	};

	void Texture2DInterface::UpdateImporter(EditorLayer& layer) const {
		if (ImGui::BeginPopupModal("texture2d_importer", nullptr, ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) {
			ImGui::Text("Select an image file to import as a 2D texture.");
			ImGui::InputText("File", &m_filePath);
			ImGui::SameLine();

			if (ImGui::Button("...")) {
				//TODO open file picker
			}

			if (ImGui::BeginCombo("Texture format", s_formatDisplayNames.at(m_textureFormat).c_str())) {
				for (const auto& [format, displayName] : s_formatDisplayNames) {
					if (ImGui::Selectable(displayName.c_str())) {
						m_textureFormat = format;
						break;
					}
				}

				ImGui::EndCombo();
			}

			ImGui::Separator();

			ImGui::BeginDisabled(!m_nameProvided);
			ImGui::InputText("Asset Name", &m_assetName);
			ImGui::EndDisabled();

			ImGui::SameLine();
			ImGui::Checkbox("##nameprovided", &m_nameProvided);

			if (ImGui::Button("Cancel")) {
				ImGui::CloseCurrentPopup();
				ImGui::EndPopup();
				return;
			}

			if (ImGui::Button("Import")) {
				try {
					if (m_nameProvided) {
						layer.GetContext()->GetAssetManager()->LoadNamed<Texture2D>(m_assetName, std::filesystem::path(m_filePath), m_textureFormat);
					} else {
						layer.GetContext()->GetAssetManager()->Load<Texture2D>(std::filesystem::path(m_filePath), m_textureFormat);
					}
					ImGui::CloseCurrentPopup();
				} catch (const std::runtime_error& error) {
					m_lastErrorMessage = error.what();
					ImGui::OpenPopup("texture2d_importer_error_message");
				}
			}

			if (ImGui::BeginPopupModal("texture2d_importer_error_message", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize)) {
				ImGui::TextColored(ImVec4(1, 1, 0.6, 1), m_lastErrorMessage.c_str());
				if (ImGui::Button("Close"))
					ImGui::CloseCurrentPopup();
				ImGui::EndPopup();
			}

			ImGui::EndPopup();
		}
	}

	void Texture2DInterface::OpenImporter(EditorLayer& layer) const {
		ImGui::OpenPopup("texture2d_importer");
	}

	void Texture2DInterface::ShowDisplay(AssetHandle handle, EditorLayer& layer) const {
		Texture2DLoader& loader = static_cast<Texture2DLoader&>(layer.GetContext()->GetAssetManager()->GetAssetLoader(handle));
		ImGui::TableNextRow();
		ImGui::TableSetColumnIndex(1);
		ImGui::Text("  File path  ");
		ImGui::TableNextColumn();

		std::string filePathDisplay = loader.m_filePath.string();
		ImGui::SetNextItemWidth(ImGui::GetColumnWidth());
		ImGui::InputText("##file_path_display", &filePathDisplay, ImGuiInputTextFlags_ReadOnly);
	}

}