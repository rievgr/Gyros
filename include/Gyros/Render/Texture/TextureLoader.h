//AssetLoader specializations for Texture2D & TextureCubemap. They both take in a file path and a format for the texture that will be created.

#pragma once

#include "Gyros/Asset/Asset.h"
#include "Gyros/Render/Texture/Texture.h"
#include "Gyros/Render/Shader/Shader.h"
#include "Gyros/Render/Vertex/VertexContainer.h"

#include <filesystem>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Gyros {

	template<>
	class AssetLoader<Texture2D> : public IAssetLoader {
		friend class AssetLoader<TextureCubemap>;
		friend class Texture2DSerializer;
		friend class Texture2DInterface;
	private:
		std::filesystem::path m_filePath;
		RenderTargetFormat m_textureFormat;
	public:
		AssetLoader(const std::filesystem::path& filePath, RenderTargetFormat format) 
			: m_filePath(filePath), m_textureFormat(format) {}

		Ref<Asset> Load(AssetHandle handle, AssetManager& assetManager, Ref<Asset> memory = nullptr) override;
	};

	const std::array<glm::mat3,6> CUBEMAP_FACE_TRANSFORMATIONS = {
			glm::rotate_slow(glm::mat4(1.0f), glm::radians(90.0f), glm::vec3(0,1,0)),
			glm::rotate_slow(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(0,1,0)),
			glm::rotate_slow(glm::mat4(1.0f), glm::radians(90.0f), glm::vec3(1,0,0)),
			glm::rotate_slow(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1,0,0)),
			glm::rotate_slow(glm::mat4(1.0f), glm::radians(0.0f), glm::vec3(0,1,0)),
			glm::rotate_slow(glm::mat4(1.0f), glm::radians(180.0f), glm::vec3(0,1,0)),
	};

	template<>
	class AssetLoader<TextureCubemap> : public IAssetLoader {
		friend class TextureCubemapSerializer;
	public:
		static Ref<Shader> equirectangularToCubemapConverter;
		static Ref<VertexContainer> xyPlaneGeometry;
	
		static void ConvertEquirectangularToCubemap(Ref<Texture2D> equirectangular, Ref<TextureCubemap> cubemap);
	private:
		static Ref<FrameBuffer> s_converterFB;

		std::filesystem::path m_filePath;
		RenderTargetFormat m_textureFormat;
	public:
		AssetLoader(const std::filesystem::path& filePath, RenderTargetFormat format) : m_filePath(filePath), m_textureFormat(format) {
			if (s_converterFB == nullptr)
				s_converterFB = MakeRef<FrameBuffer>();
		}

		Ref<Asset> Load(AssetHandle handle, AssetManager& assetManager, Ref<Asset> memory = nullptr) override;
	};

	using Texture2DLoader = AssetLoader<Texture2D>;
	using TextureCubemapLoader = AssetLoader<TextureCubemap>;
}