#include "Gyros/Render/Pipeline/LDRConversionPass.h"

namespace Gyros {

	const TypedDataKey<float> EXPOSURE;
	const TypedDataKey<float> GAMMA;

	Ref<Shader> LDRConversionPass::conversionShader;
	Ref<VertexContainer> LDRConversionPass::xyPlaneGeometry;

	void LDRConversionPass::Run(PipelineData& data, Ref<Camera> camera) {
		if (conversionShader == nullptr || xyPlaneGeometry == nullptr) {
			GS_WARN("LDRConversionPass quitting, some of the required data wasn't provided: (Shader: {}, Plane: {})", conversionShader != nullptr, xyPlaneGeometry != nullptr);
			return;
		}

		IntermediaryFrameBuffers framebuffers = data.Get(INTERMEDIARY_FRAMEBUFFERS);
		Ref<Texture2D> input = CastRefDynamic<Texture2D>(framebuffers.framebuffers[framebuffers.lastUsed]->GetAttachment(FBAttachment::COLOR_0));
		if (input == nullptr) {
			GS_WARN("LDRConversionPass quitting, the input framebuffer must have a Texture2D color attachment");
			return;
		}

		conversionShader->Use();
		conversionShader->SetUniform("exposure", data.GetOrDefault(EXPOSURE, 1.0f));
		conversionShader->SetUniform("gamma", data.GetOrDefault(GAMMA, 2.2f));
		input->Bind(0);

		if (IsLastPass) {
			data.Get(OUTPUT_FRAMEBUFFER)->Bind(true);
		} else {
			framebuffers.framebuffers[framebuffers.lastUsed == 0 ? 1 : 0]->Bind(true);
			framebuffers.lastUsed = framebuffers.lastUsed == 0 ? 1 : 0;
		}
		
		data.Get(OUTPUT_FRAMEBUFFER)->ClearAttachment(FBAttachment::COLOR_0, glm::vec4(0, 1, 1, 1));
		xyPlaneGeometry->Bind();
		xyPlaneGeometry->Draw();
	}

}