#include "Gyros/Asset/AssetSerializer.h"

namespace Gyros {

	bool AssetSerializers::HasSerializer(AssetType type) {
		return m_serializers.contains(type);
	}

	IAssetSerializer& AssetSerializers::GetAssetSerializer(AssetType type) {
		THROW_IFN(HasSerializer(type));
		return *m_serializers.at(type);
	}

	AssetType AssetSerializers::DeserializeType(const std::string& serializableType) {
		THROW_IFN(m_serializableTypes.contains(serializableType));
		return m_serializableTypes.at(serializableType);
	}

	void AssetSerializers::RegisterSerializer(AssetType type, UniqueRef<IAssetSerializer> serializer) {
		if (m_serializers.contains(type)) {
			m_serializableTypes.erase(m_serializers.at(type)->GetSerializedType());
			m_serializers.erase(type);
		}

		THROW_IF_MESSAGE(m_serializableTypes.contains(serializer->GetSerializedType()), "Serializable type clash {} (with {})", type.name(), m_serializableTypes.at(serializer->GetSerializedType()).name());
		m_serializableTypes.insert(std::make_pair(serializer->GetSerializedType(), type));
		m_serializers.insert(std::make_pair(type, std::move(serializer)));
	}

	void AssetManagerSerializer::SerializeAsset(AssetHandle handle) {
		IAssetSerializer& serializer = m_assetSerializers->GetAssetSerializer(m_assetManager->GetAsset(handle)->GetAssetType());

		json::jobject assetDataObject;
		serializer.Serialize(handle, *this, assetDataObject);

		json::jobject assetObject;
		assetObject["type"] = serializer.GetSerializedType();
		assetObject["data"] = assetDataObject;

		m_json[std::to_string(handle)] = assetObject;
	}

	Ref<Asset> AssetManagerSerializer::DeserializeAsset(AssetHandle handle) {
		json::jobject assetInput = m_json[std::to_string(handle)];
		THROW_IFN(assetInput.has_key("type") && assetInput.has_key("data"));
		if (m_assetManager->IsValidAsset(handle))
			return m_assetManager->GetAsset(handle);

		AssetType type = m_assetSerializers->DeserializeType(assetInput["type"]);
		IAssetSerializer& serializer = m_assetSerializers->GetAssetSerializer(type);

		serializer.Deserialize(handle, *this, assetInput["data"].as_object());
		return m_assetManager->GetAsset(handle);
	}

	void AssetManagerSerializer::Serialize() {
		for (const auto& [handle, asset] : *m_assetManager) {
			if (m_assetSerializers->HasSerializer(asset->GetAssetType()))
				SerializeAsset(handle);
		}
	}

	void AssetManagerSerializer::Deserialize() {
		for (const std::string& rawHandle : m_json.list_keys()) {
			DeserializeAsset(stoull(rawHandle));
		}
	}

}