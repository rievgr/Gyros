#pragma once

#include "Gyros/Render/Texture/TextureLoader.h"
#include "Gyros/Asset/AssetSerializer.h"

namespace Gyros {

	class Texture2DSerializer : public IAssetSerializer {
	private:
		std::string m_serializableType = "Texture2D";
	public:
		const std::string & GetSerializedType() const override {
			return m_serializableType;
		}

		void Serialize(AssetHandle handle,AssetManagerSerializer& assetManagerSerializer,json::jobject& output) const override;
		void Deserialize(AssetHandle handle,AssetManagerSerializer& assetManagerSerializer,const json::jobject& input) const override;
	};

	class TextureCubemapSerializer : public IAssetSerializer {
	private:
		std::string m_serializableType = "TextureCubemap";
	public:
		const std::string& GetSerializedType() const override {
			return m_serializableType;
		}

		void Serialize(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, json::jobject& output) const override;
		void Deserialize(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, const json::jobject& input) const override;
	};
}