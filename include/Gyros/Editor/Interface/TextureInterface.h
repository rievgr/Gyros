#pragma once

#include "Gyros/Editor/EditorLayer.h"
#include "Gyros/Render/Texture/TextureLoader.h"

namespace Gyros {

	class Texture2DInterface : public AssetInterface {
	private:
		static const std::unordered_map<RenderTargetFormat, std::string> s_formatDisplayNames;

		mutable std::string m_filePath;
		mutable RenderTargetFormat m_textureFormat;

		mutable std::string m_assetName;
		mutable bool m_nameProvided = false;

		mutable std::string m_lastErrorMessage;
	public:
		Texture2DInterface() : AssetInterface("2D Texture", true), m_textureFormat(RenderTargetFormat::RGBA_32F) {}

		void UpdateImporter(EditorLayer& layer) const override;
		void OpenImporter(EditorLayer& layer) const override;

		void ShowDisplay(AssetHandle handle, EditorLayer& layer) const override;
	};

}