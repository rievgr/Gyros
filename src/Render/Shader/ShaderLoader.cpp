#include "Gyros/Render/Shader/ShaderLoader.h"
#include "Gyros/FileUtil.h"

namespace Gyros {

	Ref<Asset> AssetLoader<Shader>::Load(AssetHandle handle, AssetManager& assetManager, Ref<Asset> memory) {
		std::array<std::string, 3> sources;
		for (int i = 0; i < 3; i++) {
			if (i == 1 && m_sourcePaths[i].empty())
				continue;

			sources[i] = ReadFile(m_sourcePaths[i]);
			for (const ShaderDefinition& definition : m_definitions) {
				for (size_t position = sources[i].find(definition.key); position != std::string::npos; position = sources[i].find(definition.key, position)) {
					sources[i].replace(position, definition.key.length(), definition.value);
				}
			}
		}

		Ref<Shader> result = MakeRef<Shader>(sources[0], sources[1], sources[2], handle);
		if (memory == nullptr) {
			return result;
		}

		Ref<Shader> previous = CastRef<Shader>(memory);
		*previous.get() = std::move(*result.get());

		return memory;
	}

}