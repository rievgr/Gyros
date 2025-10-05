//AssetLoader specialization for environments, only needs a file path (textures are HDR, format is RGB_32F)

#pragma once

#include "Gyros/Render/Environment/Environment.h"
#include "Gyros/Render/Texture/TextureLoader.h"
#include "Gyros/Render/Vertex/VertexContainer.h"

namespace Gyros {

	template<>
	class AssetLoader<Environment> : public IAssetLoader {
		friend class EnvironmentSerializer;
		friend class EnvironmentInterface;
	public:
		static Ref<Shader> convolutionShader;
		static Ref<Shader> prefilterConvolutionShader;
		static Ref<VertexContainer> xyPlaneGeometry;

		static void GenerateIrradianceMap(Ref<TextureCubemap> environmentMap, Ref<TextureCubemap> target, float step);
		static void GeneratePrefilteredEnvironmentMap(Ref<TextureCubemap> environmentMap, Ref<TextureCubemap> target, unsigned int mips, int samples);
	private:
		static Ref<FrameBuffer> s_generatorFB;
		
	public:
		std::filesystem::path filePath;

		AssetLoader(const std::filesystem::path& filePath) : filePath(filePath) {
			if (s_generatorFB == nullptr)
				s_generatorFB = MakeRef<FrameBuffer>();
		}

		Ref<Asset> Load(AssetHandle handle, AssetManager& assetManager, Ref<Asset> memory = nullptr);
	};

	using EnvironmentLoader = AssetLoader<Environment>;
}