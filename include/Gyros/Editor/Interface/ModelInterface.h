#pragma once

#include "Gyros/Editor/EditorLayer.h"
#include "Gyros/Render/Model/GeometryLoader.h"
#include <list>

namespace Gyros {

	class ModelInterface : public AssetInterface {
	private:
		mutable std::string m_filePath;
		mutable bool m_loadMaterials = false;
		mutable bool m_createEntity = true;

		mutable std::string m_assetName;
		mutable bool m_hasName = false;

		mutable std::string m_lastErrorMessage;
	public:
		ModelInterface() : AssetInterface("Model", true) {}

		void UpdateImporter(EditorLayer& layer) const override;
		void OpenImporter(EditorLayer& layer) const override;

		void ShowDisplay(AssetHandle handle, EditorLayer& layer) const override;
	};

}