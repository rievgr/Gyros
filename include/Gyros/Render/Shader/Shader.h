/*

Wrapper for shaders. Also provides a UniformSetter struct to enable easily setting custom uniform types. All the arguments passed in to SetUniform are forwarded to the uniform setter. 
A good example on UniformSetter Gyros/Render/Model/Material.h

*/

#pragma once

#include "Gyros/common.h"
#include "Gyros/Asset/Asset.h"
#include <string>
#include <glm/glm.hpp>
#include <vector>
#include <format>

namespace Gyros {

	class Shader : public Asset {
	public:
		template <typename T>
		struct UniformSetter {
			static void Set(Shader& shader, const std::string& uniformID, const T& value) {
				shader._SetUniform(uniformID, value);
			}
		};
	private:
		unsigned int m_id;
		std::vector<std::pair<unsigned int, unsigned int>> m_cachedBindingPoints;

		void _SetUniform(const std::string& uniformID, int value);
		void _SetUniform(const std::string& uniformID, unsigned int value);
		void _SetUniform(const std::string& uniformID, float value);
		void _SetUniform(const std::string& uniformID, const glm::vec2& value);
		void _SetUniform(const std::string& uniformID, const glm::vec3& value);
		void _SetUniform(const std::string& uniformID, const glm::vec4& value);
		void _SetUniform(const std::string& uniformID, const glm::mat3& value);
		void _SetUniform(const std::string& uniformID, const glm::mat4& value);
	public:
		Shader(const std::string& vertexSource, const std::string& fragmentSource, AssetHandle handle = INVALID_ASSET);
		Shader(const std::string& vertexSource, const std::string& geometrySource, const std::string& fragmentSource, AssetHandle handle = INVALID_ASSET);
		~Shader();

		Shader(Shader&& other) noexcept;
		Shader& operator=(Shader&& other) noexcept;

		void Use();

		unsigned int GetID() const {
			return m_id; 
		}

		int GetUniformInt(const std::string& uniformID);

		template <typename T>
		void SetUniform(const std::string& uniformID, const T& value) {
			UniformSetter<T>::Set(*this, uniformID, value);
		}

		template <typename T>
		void SetUniformArray(const std::string& uniformID, const T values[], int amount) {
			for (int i = 0; i < amount; i++)
				SetUniform<T>(std::format("{}[{}]", uniformID, i), values[i]);
		}

		template <typename T, size_t SIZE>
		void SetUniformArray(const std::string& uniformID, const std::array<T, SIZE> values) {
			SetUniformArray<T>(uniformID, values.data(), SIZE);
		}

		template <typename T>
		void SetUniformArray(const std::string& uniformID, const std::vector<T> values) {
			SetUniformArray<T>(uniformID, values.data(), values.size());
		}
	};
}