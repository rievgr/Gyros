#pragma once

#include "Gyros/Render/Model/GeometryLoader.h"
#include "Gyros/Asset/AssetSerializer.h"

namespace Gyros {

	class GeometrySerializer : public IAssetSerializer {
	private:
		std::string m_serializableType = "Geometry";
	public:
		const std::string& GetSerializedType() const override {
			return m_serializableType;
		}

		void Serialize(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, json::jobject& output) const override {
			GeometryLoader& loader = assetManagerSerializer.GetAssetManager()->GetLoader<Geometry>(handle);
			output["file_path"] = loader.filePath.string();
			output["load_materials"] = loader.loadMaterials;
		}

		void Deserialize(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, const json::jobject& input) const override {
			std::filesystem::path filePath = input["file_path"].as_string();
			bool loadMaterials = input["load_materials"].is_true();

			assetManagerSerializer.GetAssetManager()->LoadAsset(typeid(Geometry), handle, MakeUniqueRef<GeometryLoader>(filePath, loadMaterials));
			GS_ASSERT(assetManagerSerializer.GetAssetManager()->IsValidAsset(handle));
		}
	};
}