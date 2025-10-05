//Pass which applies lighting and other effects based on an items material
/*
Inputs:
 - Irradiance & prefiltered environment map
*/

#pragma once

#include "Gyros/Render/Pipeline/Pipeline.h"
#include "Gyros/Render/Shader/Shader.h"
#include "Gyros/Render/Texture/Texture.h"
#include "Gyros/Render/Model/Material.h"

#include <glm/glm.hpp>

namespace Gyros {

	extern const TypedDataKey<Ref<TextureCubemap>> IRRADIANCE_MAP;
	extern const TypedDataKey<Ref<TextureCubemap>> PREFILTERED_ENVIRONMENT_MAP;

	class LightingPass : public RenderingPass {
	public:
		static Ref<Shader> simpleShader;
		static Ref<Shader> pbrShader;
		static Ref<Texture2D> brdfIntegrationMap;
		static Ref<Texture3D> jitteredPCFFilter;
		
		void Run(PipelineData& data, Ref<Camera> camera) override;
	private:
		Ref<Shader> SetupSimpleShader(Ref<Camera> camera, const glm::mat4& model);
		Ref<Shader> SetupPBRShader(Ref<Camera> camera, PipelineData& data, const glm::mat4& model);
	};

	Ref<Texture3D> GenerateJitteredPCFFilter(unsigned int samplingWindowSize, unsigned int filterSize);
}