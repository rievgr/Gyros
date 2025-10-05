#pragma once

#include "Gyros/Asset/Asset.h"
#include "Gyros/Render/Texture/Texture.h"
#include "Gyros/Render/Shader/Shader.h"
#include <unordered_map>
#include <variant>

#include <glad/glad.h>

namespace Gyros {

	inline const std::string NORMAL_MAP = "u_normal";

	inline const std::string SIMPLE_COLOR = "u_simpleColor";

	inline const std::string PBR_BASE_COLOR = "u_baseColor";
	inline const std::string PBR_METALLIC = "u_metallic";
	inline const std::string PBR_ROUGHNESS = "u_roughness";
	inline const std::string PBR_AMBIENT_OCCLUSION = "u_ambientOcclusion";

	using MaterialProperty = std::variant<Ref<Texture2D>, glm::vec4, glm::vec3, glm::vec2, float>;

	inline bool IsMaterialPropertyValid(const MaterialProperty& property) {
		return !std::holds_alternative<Ref<Texture2D>>(property) || std::get<Ref<Texture2D>>(property) != nullptr;
	}

	inline bool IsTextureProperty(const MaterialProperty& property) {
		return IsMaterialPropertyValid(property) && std::holds_alternative<Ref<Texture2D>>(property);
	}

	inline bool IsValueProperty(const MaterialProperty& property) {
		return IsMaterialPropertyValid(property) && !std::holds_alternative<Ref<Texture2D>>(property);
	}

	class Material : public Asset {
	private:
		std::unordered_map<std::string, MaterialProperty> m_properties;
	public:
		Material(AssetHandle handle = INVALID_ASSET) : Asset(typeid(Material), handle) {}

		Material(const Material& other) = default;
		Material& operator=(const Material& other) = default;

		bool HasProperty(const std::string& propertyKey) const {
			return m_properties.contains(propertyKey);
		}

		bool HasValidProperty(const std::string& propertyKey) const {
			return HasProperty(propertyKey) && IsMaterialPropertyValid(m_properties.at(propertyKey));
		}

		bool HasTextureProperty(const std::string& propertyKey) const {
			return HasProperty(propertyKey) && IsTextureProperty(m_properties.at(propertyKey));
		}

		bool HasValueProperty(const std::string& propertyKey) const {
			return HasProperty(propertyKey) && IsValueProperty(m_properties.at(propertyKey));
		}

		MaterialProperty& GetProperty(const std::string& propertyKey) {
			THROW_IFN(m_properties.contains(propertyKey));
			return m_properties.at(propertyKey);
		}

		void SetProperty(const std::string& propertyKey, const MaterialProperty& property) {
			m_properties[propertyKey] = property;
		}

		std::unordered_map<std::string, MaterialProperty>::iterator begin() { return m_properties.begin(); }
		std::unordered_map<std::string, MaterialProperty>::const_iterator begin() const { return m_properties.begin(); }
		std::unordered_map<std::string, MaterialProperty>::iterator end() { return m_properties.end(); }
		std::unordered_map<std::string, MaterialProperty>::const_iterator end() const { return m_properties.end(); }
	};

	template<>
	struct Shader::UniformSetter<MaterialProperty> {
		static void Set(Shader& shader, const std::string& uniformID, const MaterialProperty& property) {
			THROW_IF_MESSAGE(!IsMaterialPropertyValid(property), "Trying to set material property uniform {} to an invalid property", uniformID);
			if (std::holds_alternative<Ref<Texture2D>>(property)) {
				shader.SetUniform(uniformID + ".texture", std::get<Ref<Texture2D>>(property));
				shader.SetUniform(uniformID + ".isTexture", true);
			} else {
				if (std::holds_alternative<glm::vec4>(property)) shader.SetUniform(uniformID + ".value", std::get<glm::vec4>(property));
				else if (std::holds_alternative<glm::vec3>(property)) shader.SetUniform(uniformID + ".value", glm::vec4(std::get<glm::vec3>(property),0));
				else if (std::holds_alternative<glm::vec2>(property)) shader.SetUniform(uniformID + ".value", glm::vec4(std::get<glm::vec2>(property), 0, 0));
				else if (std::holds_alternative<float>(property)) shader.SetUniform(uniformID + ".value", glm::vec4(std::get<float>(property), 0,0,0));
				shader.SetUniform(uniformID + ".isTexture", false);
			}
		}
	};
}