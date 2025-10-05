#pragma once

#include "Gyros/Asset/Asset.h"
#include <json.h>

namespace Gyros {

	class AssetManagerSerializer;

	class IAssetSerializer {
	public:
		virtual const std::string& GetSerializedType() const = 0;

		virtual void Serialize(
			AssetHandle handle,
			AssetManagerSerializer& assetManagerSerializer, 
			json::jobject& output
		) const = 0;

		virtual void Deserialize(
			AssetHandle handle,
			AssetManagerSerializer& assetManagerSerializer,
			const json::jobject& input
		) const = 0;
	};

	class AssetSerializers {
	private:
		std::unordered_map<AssetType, UniqueRef<IAssetSerializer>> m_serializers;
		std::unordered_map<std::string, AssetType> m_serializableTypes;
	public:
		bool HasSerializer(AssetType type);

		void RegisterSerializer(AssetType type, UniqueRef<IAssetSerializer> serializer);

		IAssetSerializer& GetAssetSerializer(AssetType type);
		AssetType DeserializeType(const std::string& serializableType);
	};

	class AssetManagerSerializer {
	private:
		Ref<AssetManager> m_assetManager;
		Ref<AssetSerializers> m_assetSerializers;

		json::jobject m_json;
	public:
		AssetManagerSerializer(Ref<AssetManager> assetManager, Ref<AssetSerializers> assetManagerSerializer)
			: m_assetManager(assetManager), m_assetSerializers(assetManagerSerializer) {}

		AssetManagerSerializer(Ref<AssetManager> assetManager, Ref<AssetSerializers> assetManagerSerializer, const json::jobject& output)
			: m_assetManager(assetManager), m_assetSerializers(assetManagerSerializer), m_json(output) {}

		Ref<AssetManager> GetAssetManager() {
			return m_assetManager;
		}

		Ref<AssetSerializers> GetAssetSerializers() {
			return m_assetSerializers;
		}

		json::jobject& GetJSON() {
			return m_json;
		}

		void SerializeAsset(AssetHandle handle);
		void Serialize();

		Ref<Asset> DeserializeAsset(AssetHandle handle);
		void Deserialize();
	};
}