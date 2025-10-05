#pragma once

#include "Gyros/Asset/AssetSerializer.h"
#include "Gyros/Entity/EntitySerializer.h"
#include "Gyros/Render/Environment/Environment.h"
#include <filesystem>

namespace Gyros {

	class Scene {
		friend void SerializeScene(const Scene& scene, const std::filesystem::path& output);
		friend void DeserializeScene(Scene& scene, const std::filesystem::path& output);
	private:
		std::string m_sceneName;

		Ref<AssetManager> m_assetManager;
		Ref<EntityRegistry> m_ecs;
	public:
		Ref<Environment> environment;

		Scene(const std::string& name) : m_sceneName(name) {
			m_assetManager = MakeRef<AssetManager>();
			m_ecs = MakeRef<EntityRegistry>();
		}

		Ref<AssetManager> GetAssetManager() const {
			return m_assetManager;
		}

		Ref<EntityRegistry> GetECS() const {
			return m_ecs;
		}

		const std::string& GetSceneName() const {
			return m_sceneName;
		}
	};

	void SerializeScene(const Scene& scene, const std::filesystem::path& output);
	void DeserializeScene(Scene& scene, const std::filesystem::path& output);

}