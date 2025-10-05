#pragma once

#include "Gyros/Render/Model/Geometry.h"
#include <filesystem>
#include <assimp/scene.h>

namespace Gyros {

	template<>
	class AssetLoader<Geometry> : public IAssetLoader {
	public:
		std::filesystem::path filePath;
		bool loadMaterials;

		AssetLoader(std::filesystem::path filePath, bool loadMaterials = false) : filePath(filePath), loadMaterials(loadMaterials) {}

		Ref<Asset> Load(AssetHandle handle, AssetManager& assetManager, Ref<Asset> memory = nullptr);
	private:
		void ProcessMesh(aiMesh* mesh, const aiScene* scene, Ref<Geometry> bundle);
		void ProcessNode(aiNode* node, const aiScene* scene, Ref<Geometry> bundle);
	};

	using GeometryLoader = AssetLoader<Geometry>;
}