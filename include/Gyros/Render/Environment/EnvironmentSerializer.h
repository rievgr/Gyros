#pragma once

#include "Gyros/Render/Environment/EnvironmentLoader.h"
#include "Gyros/Asset/AssetSerializer.h"

namespace Gyros {

	class EnvironmentSerializer : public IAssetSerializer {
	private:
		std::string m_serializableType = "Environment";
	public:
		const std::string& GetSerializedType() const override {
			return m_serializableType;
		}

		void Serialize(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, json::jobject& output) const override {
			output["file_path"] = assetManagerSerializer.GetAssetManager()->GetLoader<Environment>(handle).filePath.string();
		}
		void Deserialize(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, const json::jobject& input) const override {
			std::filesystem::path filePath = input["file_path"].as_string();
			assetManagerSerializer.GetAssetManager()->LoadAsset(typeid(Environment), handle, MakeUniqueRef<EnvironmentLoader>(filePath));
		}
	};
}