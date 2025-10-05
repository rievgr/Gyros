#pragma once

#include "Gyros/Editor/EditorLayer.h"
#include "Gyros/Render/Model/GeometryLoader.h"

namespace Gyros {

	class MaterialInterface : public AssetInterface {
	private:
		mutable std::string m_lastErrorMessage;
		mutable std::unordered_set<AssetHandle> m_activeEditors;

		Ref<Texture2D> m_defaultTexture;
	public:
		MaterialInterface(Ref<Texture2D> defaultTexture) : AssetInterface("Material", false), m_defaultTexture(defaultTexture) {}
		void ShowDisplay(AssetHandle handle, EditorLayer& layer) const override;
	};

}