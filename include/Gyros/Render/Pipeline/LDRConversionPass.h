#pragma once

#include "Gyros/Render/Pipeline/Pipeline.h"
#include "Gyros/Render/Shader/Shader.h"
#include "Gyros/Render/Vertex/VertexContainer.h"

namespace Gyros {

	extern const TypedDataKey<float> EXPOSURE;
	extern const TypedDataKey<float> GAMMA;

	class LDRConversionPass : public RenderingPass {
	public:
		static Ref<Shader> conversionShader;
		static Ref<VertexContainer> xyPlaneGeometry;

		bool IsLastPass = true;

		void Run(PipelineData& data, Ref<Camera> camera) override;
	};

}