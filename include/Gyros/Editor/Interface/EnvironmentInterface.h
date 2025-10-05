#pragma once

#include "Gyros/Editor/EditorLayer.h"
#include "Gyros/Render/Environment/EnvironmentLoader.h"

namespace Gyros {

	class EnvironmentInterface : public AssetInterface {
	private:
		mutable std::string m_filePath;
		mutable std::string m_assetName;
		mutable bool m_hasName = false;
		
		mutable std::string m_lastErrorMessage;
	public:
		EnvironmentInterface() : AssetInterface("Environment", true) {}

		void UpdateImporter(EditorLayer& layer) const override;
		void OpenImporter(EditorLayer& layer) const override;

		void ShowDisplay(AssetHandle handle, EditorLayer& layer) const override;
	};

}