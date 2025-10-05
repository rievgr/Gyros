#include "Gyros/Render/Pipeline/Pipeline.h"
#include "Gyros/Render/Lighting.h"

namespace Gyros {

	const TypedDataKey<std::vector<RenderUnit>> RENDER_LIST;
	const TypedDataKey<std::vector<DirectionalLight>> DIRECTIONAL_LIGHTS;
	const TypedDataKey<std::vector<PointLight>> POINT_LIGHTS;
	const TypedDataKey<std::vector<SpotLight>> SPOT_LIGHTS;

	const TypedDataKey<IntermediaryFrameBuffers> INTERMEDIARY_FRAMEBUFFERS;
	const TypedDataKey<Ref<FrameBuffer>> OUTPUT_FRAMEBUFFER;

	void RenderingPipeline::Run(Ref<Camera> camera) {
		for (std::unique_ptr<RenderingPass>& pass : m_passes)
			pass->Run(*m_pipelineData, camera);
	}

	void RenderingPipeline::Reset() {
		m_pipelineData->GetOrDefault(RENDER_LIST).clear();
		m_pipelineData->GetOrDefault(DIRECTIONAL_LIGHTS).clear();
		m_pipelineData->GetOrDefault(POINT_LIGHTS).clear();
		m_pipelineData->GetOrDefault(SPOT_LIGHTS).clear();

		if (m_pipelineData->Contains(INTERMEDIARY_FRAMEBUFFERS)) {
			for (int i = 0; i < 2; i++) {
				Ref<FrameBuffer> framebuffer = m_pipelineData->Get(INTERMEDIARY_FRAMEBUFFERS).framebuffers[i];
				framebuffer->Bind(false);
				framebuffer->ClearAttachment(FBAttachment::COLOR_0, glm::vec4(1, 0, 1, 1));
				framebuffer->ClearAttachment(FBAttachment::STENCIL, 255);
				framebuffer->ClearAttachment(FBAttachment::DEPTH, 1.0f);
			}
		}

		if (m_pipelineData->Contains(OUTPUT_FRAMEBUFFER)) {
			Ref<FrameBuffer> framebuffer = m_pipelineData->Get(OUTPUT_FRAMEBUFFER);
			framebuffer->Bind(false);
			framebuffer->ClearAttachment(FBAttachment::COLOR_0, glm::vec4(1, 0, 1, 1));
		}

		for (std::unique_ptr<RenderingPass>& pass : m_passes)
			pass->Reset(*m_pipelineData);
	}

	void RenderingPipeline::PushPassFront(std::unique_ptr<RenderingPass> pass) {
		m_passes.push_front(std::move(pass));
	}

	void RenderingPipeline::PushPassBack(std::unique_ptr<RenderingPass> pass) {
		m_passes.push_back(std::move(pass));
	}
}