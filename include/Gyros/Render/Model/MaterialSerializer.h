#pragma once

#include "Gyros/Render/Model/Material.h"
#include "Gyros/Asset/AssetSerializer.h"
#include <glm/gtc/type_ptr.hpp>

namespace Gyros {

	inline void SerializeProperty(const std::string& key, const Ref<Texture>& value, json::jobject& output) { output[key] = std::to_string(value->GetAssetHandle()); }
	inline void SerializeProperty(const std::string& key, const glm::vec4& value, json::jobject& output) { output[key] = std::vector<float>(glm::value_ptr(value), glm::value_ptr(value) + 4); }
	inline void SerializeProperty(const std::string& key, const glm::vec3& value, json::jobject& output) { output[key] = std::vector<float>(glm::value_ptr(value), glm::value_ptr(value) + 4); }
	inline void SerializeProperty(const std::string& key, const glm::vec2& value, json::jobject& output) { output[key] = std::vector<float>(glm::value_ptr(value), glm::value_ptr(value) + 4); }
	inline void SerializeProperty(const std::string& key, const float& value, json::jobject& output) { output[key] = value; }

	void SerializeMaterial(const Material& material, json::jobject& output);

	MaterialProperty DeserializeProperty(AssetManagerSerializer& assetManagerSerializer, const json::jobject& input, const std::string& key);
	Ref<Material> DeserializeMaterial(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, const json::jobject& input);

	class MaterialSerializer : public IAssetSerializer {
	private:
		std::string m_serializableType = "Material";
	public:
		const std::string& GetSerializedType() const override {
			return m_serializableType;
		}

		void Serialize(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, json::jobject& output) const override {
			SerializeMaterial(*assetManagerSerializer.GetAssetManager()->Get<Material>(handle), output);
		}

		void Deserialize(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, const json::jobject& input) const override {
			DeserializeMaterial(handle, assetManagerSerializer, input);
		}
	};
}