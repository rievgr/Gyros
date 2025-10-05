#include "Gyros/Render/Texture/TextureSerializer.h"

namespace Gyros {

	void Texture2DSerializer::Serialize(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, json::jobject& output) const {
		Texture2DLoader& loader = assetManagerSerializer.GetAssetManager()->GetLoader<Texture2D>(handle);
		output["file_path"] = loader.m_filePath.string();
		output["texture_format"] = (unsigned int)loader.m_textureFormat;
	}

	void Texture2DSerializer::Deserialize(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, const json::jobject& input) const {
		std::filesystem::path filePath((std::string)input["file_path"]);
		RenderTargetFormat textureFormat = static_cast<RenderTargetFormat>((unsigned int)input["texture_format"]);

		assetManagerSerializer.GetAssetManager()->LoadAsset(typeid(Texture2D), handle, MakeUniqueRef<Texture2DLoader>(filePath, textureFormat));
	}

	void TextureCubemapSerializer::Serialize(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, json::jobject& output) const {
		TextureCubemapLoader& loader = assetManagerSerializer.GetAssetManager()->GetLoader<TextureCubemap>(handle);
		output["file_path"] = loader.m_filePath.string();
		output["texture_format"] = (unsigned int)loader.m_textureFormat;
	}

	void TextureCubemapSerializer::Deserialize(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, const json::jobject& input) const {
		std::filesystem::path filePath((std::string)input["file_path"]);
		RenderTargetFormat textureFormat = static_cast<RenderTargetFormat>((unsigned int)input["texture_format"]);
		
		assetManagerSerializer.GetAssetManager()->LoadAsset(typeid(TextureCubemap), handle, MakeUniqueRef<TextureCubemapLoader>(filePath, textureFormat));
	}
}