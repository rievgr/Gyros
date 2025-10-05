#include "Gyros/Render/Model/GeometryLoader.h"
#include <assimp/postprocess.h>
#include <assimp/Importer.hpp>

namespace Gyros {

	void GeometryLoader::ProcessMesh(aiMesh* mesh, const aiScene* scene, Ref<Geometry> bundle) {
		bool hasTextureCoordinates = mesh->mTextureCoords[0] != nullptr;
		std::vector<float> vertexData;
		std::vector<unsigned int> indices;

		for (int i = 0; i < mesh->mNumVertices; i++) {
			vertexData.push_back(mesh->mVertices[i].x);
			vertexData.push_back(mesh->mVertices[i].y);
			vertexData.push_back(mesh->mVertices[i].z);

			if (hasTextureCoordinates) {
				vertexData.push_back(mesh->mTextureCoords[0][i].x);
				vertexData.push_back(mesh->mTextureCoords[0][i].y);
			}

			vertexData.push_back(mesh->mNormals[i].x);
			vertexData.push_back(mesh->mNormals[i].y);
			vertexData.push_back(mesh->mNormals[i].z);
			vertexData.push_back(mesh->mTangents[i].x);
			vertexData.push_back(mesh->mTangents[i].y);
			vertexData.push_back(mesh->mTangents[i].z);
			vertexData.push_back(mesh->mBitangents[i].x);
			vertexData.push_back(mesh->mBitangents[i].y);
			vertexData.push_back(mesh->mBitangents[i].z);
		}

		for (int i = 0; i < mesh->mNumFaces; i++) {
			for (int j = 0; j < mesh->mFaces[i].mNumIndices; j++) {
				indices.push_back(mesh->mFaces[i].mIndices[j]);
			}
		}

		VertexAttributeLayout layout;
		layout.PushAttributeFloat(3);

		if (hasTextureCoordinates)
			layout.PushAttributeFloat(2);

		layout.PushAttributeFloat(3);
		layout.PushAttributeFloat(3);
		layout.PushAttributeFloat(3);

		Ref<VertexContainer> geometry = MakeRef<VertexContainer>();
		geometry->UploadData(vertexData.size() * sizeof(float), vertexData.data());
		geometry->UploadIndices(indices.size(), indices.data());
		geometry->SetLayout(layout);

		bundle->vertexContainers.push_back(geometry);
	}

	void GeometryLoader::ProcessNode(aiNode* node, const aiScene* scene, Ref<Geometry> bundle) {
		for (int i = 0; i < node->mNumMeshes; i++) {
			ProcessMesh(scene->mMeshes[node->mMeshes[i]], scene, bundle);
		}

		for (int i = 0; i < node->mNumChildren; i++)
			ProcessNode(node->mChildren[i], scene, bundle);
	}

	Ref<Asset> GeometryLoader::Load(AssetHandle handle, AssetManager& assetManager, Ref<Asset>) {
		Assimp::Importer importer;

		const aiScene* scene = importer.ReadFile(filePath.string(), aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals | aiProcess_CalcTangentSpace | aiProcess_OptimizeMeshes);
		if (scene == nullptr || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) != 0 || scene->mRootNode == nullptr)
			THROW("{}", importer.GetErrorString());

		Ref<Geometry> bundle = MakeRef<Geometry>(handle);
		ProcessNode(scene->mRootNode, scene, bundle);
		return bundle;
	}
}