//Pass which draws a skybox
//Inputs: skybox cubemap

#pragma once

#include "Gyros/Render/Pipeline/Pipeline.h"
#include "Gyros/Render/Shader/Shader.h"
#include "Gyros/Render/Vertex/VertexContainer.h"

namespace Gyros {

	extern const TypedDataKey<Ref<TextureCubemap>> SKYBOX;

	class SkyboxPass : public RenderingPass {
	public:
		static Ref<Shader> skyboxShader;
		static Ref<VertexContainer> cubeGeometry;

		void Run(PipelineData& data, Ref<Camera> camera) override;
	};
}