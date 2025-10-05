#include "Gyros/Render/Pipeline/ScreenGeometryPass.h"
#include <glad/glad.h>

namespace Gyros {

	const TypedDataKey<Ref<Texture2D>> POSITION_METALLIC_BUFFER_KEY;
	const TypedDataKey<Ref<Texture2D>> NORMAL_ROUGHNESS_BUFFER_KEY;
	const TypedDataKey<Ref<Texture2D>> BASE_COLOR_EMISSIVE_BUFFER_KEY;

	Ref<Shader> ViewGeometryPass::viewGeometryPassShader;

	void ViewGeometryPass::Run(PipelineData& data, Ref<Camera> camera) {
		GS_ASSERT_MESSAGE(false, "Change the framebuffer stuff");
#if 0
		if (viewGeometryPassShader == nullptr) {
			GS_WARN("ViewGeometryPass quitting, shader not provided");
			return;
		}

		m_workFB->Bind(true);
		m_workFB->ClearAttachment(FBAttachment::COLOR_0, glm::vec4(0, 0, 0, -1));
		m_workFB->ClearAttachment(FBAttachment::COLOR_1, glm::vec4(0, 0, 0, -1));
		m_workFB->ClearAttachment(FBAttachment::COLOR_2, glm::vec4(0, 0, 0, -1));
		m_workFB->ClearAttachment(FBAttachment::DEPTH, 1.0f);

		viewGeometryPassShader->Bind();
		viewGeometryPassShader->SetUniform("cameraTransformation", camera->GetProjection() * camera->GetView());

		for (RenderUnit& item : data.Get(RENDER_LIST)) {
			if (item.batch.material->index() != MaterialType::PBR)
				continue;

			glm::mat4 model = item.transformation;
			viewGeometryPassShader->SetUniform("model", model);
			viewGeometryPassShader->SetUniform("normalMatrix", glm::mat3(glm::transpose(glm::inverse(model))));

			PBRMaterial& material = std::get<PBRMaterial>(*item.batch.material);
			viewGeometryPassShader->SetUniform("u_baseColor", material.baseColor, 0);
			viewGeometryPassShader->SetUniform("u_metallic", material.metalness, 1);
			viewGeometryPassShader->SetUniform("u_roughness", material.roughness, 2);

			viewGeometryPassShader->SetUniform("useNormalMap", material.normal != nullptr);
			if (material.normal != nullptr)
				viewGeometryPassShader->SetUniform("normalMap", material.normal, 4);

			item.batch.geometry->Bind();
			item.batch.geometry->Draw();
		}
#endif
	}

	void ViewGeometryPass::Reset(PipelineData& data) {
#if 0
		if (m_workFB == nullptr)
			m_workFB = std::make_shared<FrameBuffer>();

		glm::uvec2 viewportSize = data.Get(INTERMEDIARY_FRAMEBUFFER)->GetPrefferedViewport();
		if(m_workFB->GetPrefferedViewport() != viewportSize) {
			Ref<Texture2D> positionMetallic = MakeRef<Texture2D>(viewportSize.x, viewportSize.y, RenderTargetFormat::RGBA_32F);
			positionMetallic->Bind();
			positionMetallic->SetParameter(GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			positionMetallic->SetParameter(GL_TEXTURE_MAG_FILTER, GL_NEAREST);

			Ref<Texture2D> normalRoughnessTexture = MakeRef<Texture2D>(viewportSize.x, viewportSize.y, RenderTargetFormat::RGBA_32F);
			normalRoughnessTexture->Bind();
			normalRoughnessTexture->SetParameter(GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			normalRoughnessTexture->SetParameter(GL_TEXTURE_MAG_FILTER, GL_NEAREST);

			Ref<Texture2D> baseColorEmissiveTexture = MakeRef<Texture2D>(viewportSize.x, viewportSize.y, RenderTargetFormat::RGBA_32F);
			baseColorEmissiveTexture->Bind();
			baseColorEmissiveTexture->SetParameter(GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			baseColorEmissiveTexture->SetParameter(GL_TEXTURE_MAG_FILTER, GL_NEAREST);

			Ref<Texture2D> depthBuffer = MakeRef<Texture2D>(viewportSize.x, viewportSize.y, RenderTargetFormat::DEPTH_32F);
			depthBuffer->Bind();
			depthBuffer->SetParameter(GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			depthBuffer->SetParameter(GL_TEXTURE_MAG_FILTER, GL_NEAREST);

			m_workFB->Bind();
			m_workFB->AddAttachment(FBAttachment::COLOR_0, positionMetallic);
			m_workFB->AddAttachment(FBAttachment::COLOR_1, normalRoughnessTexture);
			m_workFB->AddAttachment(FBAttachment::COLOR_2, baseColorEmissiveTexture);
			m_workFB->AddAttachment(FBAttachment::DEPTH, depthBuffer);

			data.Set(POSITION_METALLIC_BUFFER_KEY, positionMetallic);
			data.Set(NORMAL_ROUGHNESS_BUFFER_KEY, normalRoughnessTexture);
			data.Set(BASE_COLOR_EMISSIVE_BUFFER_KEY, baseColorEmissiveTexture);
		}
#endif
	}

}