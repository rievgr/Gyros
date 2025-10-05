#include "Gyros/Render/Model/MaterialSerializer.h"

namespace Gyros {

	void SerializeMaterial(const Material& material, json::jobject& output) {
		for (const auto& [propertyKey, property] : material) {
			std::visit([&](auto&& args) { SerializeProperty(propertyKey, args, output); }, property);
		}
	}

	MaterialProperty DeserializeProperty(AssetManagerSerializer& assetManagerSerializer, const json::jobject& input, const std::string& key) {
		if (input[key].is_string()) {
			AssetHandle handle = stoull(input[key].as_string());
			return CastRef<Texture2D>(assetManagerSerializer.DeserializeAsset(handle));
		}

		if (input[key].is_number())
			return (float)input[key];

		std::vector<float> value = input[key].as_array<float>();
		switch (value.size()) {
		case 2: return glm::make_vec2(value.data());
		case 3: return glm::make_vec3(value.data());
		case 4: return glm::make_vec4(value.data());
		};

		THROW("Can't deserialize material property, json is invalid");
	}

	Ref<Material> DeserializeMaterial(AssetHandle handle, AssetManagerSerializer& assetManagerSerializer, const json::jobject& input) {
		Ref<Material> material = MakeRef<Material>(handle);
		for (const std::string& propertyKey : input.list_keys())
			material->SetProperty(propertyKey, DeserializeProperty(assetManagerSerializer, input, propertyKey));

		assetManagerSerializer.GetAssetManager()->Load<Material>(material);
		return material;
	}
}