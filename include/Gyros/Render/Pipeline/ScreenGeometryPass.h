//Screen geometry pass, more on this later

#pragma once

#include "Gyros/Render/Pipeline/Pipeline.h"
#include "Gyros/Render/Shader/Shader.h"
#include "Gyros/Render/Texture/Texture.h"

namespace Gyros {

	extern const TypedDataKey<Ref<Texture2D>> POSITION_METALLIC_BUFFER_KEY;
	extern const TypedDataKey<Ref<Texture2D>> NORMAL_ROUGHNESS_BUFFER_KEY;
	extern const TypedDataKey<Ref<Texture2D>> BASE_COLOR_EMISSIVE_BUFFER_KEY;

	class ViewGeometryPass : public RenderingPass {
	private:
		Ref<FrameBuffer> m_workFB;
	public:
		static Ref<Shader> viewGeometryPassShader;

		void Run(PipelineData& data, Ref<Camera> camera) override;
		void Reset(PipelineData& data) override;
	};
}