#include "Gyros/Render/Environment/EnvironmentLoader.h"
#include <glad/glad.h>

namespace Gyros {

	Ref<Shader> AssetLoader<Environment>::convolutionShader;
	Ref<Shader> AssetLoader<Environment>::prefilterConvolutionShader;
	Ref<VertexContainer> AssetLoader<Environment>::xyPlaneGeometry;
	Ref<FrameBuffer> AssetLoader<Environment>::s_generatorFB;

	void AssetLoader<Environment>::GenerateIrradianceMap(Ref<TextureCubemap> environmentMap, Ref<TextureCubemap> target, float step) {
		THROW_IF(convolutionShader == nullptr);

		s_generatorFB->Bind();
		s_generatorFB->AddAttachment(FBAttachment::COLOR_0, target);
		s_generatorFB->UpdateState();

		GS_ASSERT(s_generatorFB->IsComplete());

		convolutionShader->Use();
		convolutionShader->SetUniformArray("faceTransformations", CUBEMAP_FACE_TRANSFORMATIONS);
		convolutionShader->SetUniform("integrationStep", step);

		environmentMap->Bind(0);
		xyPlaneGeometry->Draw();
	}

	void AssetLoader<Environment>::GeneratePrefilteredEnvironmentMap(Ref<TextureCubemap> environmentMap, Ref<TextureCubemap> target, unsigned int mips, int samples) {
		THROW_IF(prefilterConvolutionShader == nullptr);

		prefilterConvolutionShader->Use();
		prefilterConvolutionShader->SetUniformArray("faceTransformations", CUBEMAP_FACE_TRANSFORMATIONS);

		environmentMap->Bind(0);
		s_generatorFB->Bind();
		for (unsigned int mip = 0; mip < mips; mip++) {
			s_generatorFB->AddAttachment(FBAttachment::COLOR_0, target, mip);
			s_generatorFB->UpdateState();

			prefilterConvolutionShader->SetUniform("roughness", (float)mip / (float)(mips-1));
			prefilterConvolutionShader->SetUniform("samples", samples);
			xyPlaneGeometry->Draw();
		}
	}

	Ref<Asset> AssetLoader<Environment>::Load(AssetHandle handle, AssetManager& assetManager, Ref<Asset> memory) {
		Ref<Environment> environment = MakeRef<Environment>(handle);
		environment->skybox = CastRef<TextureCubemap>(TextureCubemapLoader(filePath, RenderTargetFormat::RGBA_32F).Load(handle, assetManager, memory));
		environment->skybox->SetParameter(GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		environment->skybox->SetParameter(GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		environment->irradianceMap = MakeRef<TextureCubemap>(64, RenderTargetFormat::RGBA_32F);
		GenerateIrradianceMap(environment->skybox, environment->irradianceMap, 0.5);
		environment->irradianceMap->Bind();
		environment->irradianceMap->SetParameter(GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		environment->irradianceMap->SetParameter(GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		environment->prefilteredEnvironmentMap = MakeRef<TextureCubemap>(1024, RenderTargetFormat::RGBA_32F, 10);
		GeneratePrefilteredEnvironmentMap(environment->skybox, environment->prefilteredEnvironmentMap, 10, 2048);
		environment->prefilteredEnvironmentMap->Bind();
		environment->prefilteredEnvironmentMap->SetParameter(GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		environment->prefilteredEnvironmentMap->SetParameter(GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	
		if (memory == nullptr)
			return environment;

		Ref<Environment> previous = CastRef<Environment>(memory);
		*previous = std::move(*environment);

		return memory;
	}
} 