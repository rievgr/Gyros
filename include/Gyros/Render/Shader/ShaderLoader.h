//AssetLoader specialization for shaders. Takes in a file path and a list of ShaderDefinitions (keywords to replace with a different string).

#pragma once

#include "Gyros/Render/Shader/Shader.h"
#include <filesystem>
#include <array>

namespace Gyros {

	struct ShaderDefinition {
		std::string key;
		std::string value;
	};

	template<>
	class AssetLoader<Shader> : public IAssetLoader {
	private:
		std::array<std::filesystem::path, 3> m_sourcePaths;
		std::vector<ShaderDefinition> m_definitions;
	public:
		AssetLoader(const std::filesystem::path& vertexPath, const std::filesystem::path& geometryPath, const std::filesystem::path& fragmentPath, const std::vector<ShaderDefinition>& definitions = {})
			: m_sourcePaths({ vertexPath, geometryPath, fragmentPath }), m_definitions(definitions) {
		}

		AssetLoader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath, const std::vector<ShaderDefinition>& definitions = {})
			: m_sourcePaths({ vertexPath, std::filesystem::path(), fragmentPath }), m_definitions(definitions) {
		}

		Ref<Asset> Load(AssetHandle handle, AssetManager& assetManager, Ref<Asset> previous = nullptr) override;
	};

}