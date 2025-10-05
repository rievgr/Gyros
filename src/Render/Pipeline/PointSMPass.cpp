#include "Gyros/Render/Pipeline/PointSMPass.h"
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <Gyros/Entity/Component/FlagsComponent.h>

namespace Gyros {

	const TypedDataKey<PointSMPassData> POINT_SM_DATA;

	Ref<Shader> PointSMPass::shadowMappingShader;

	void PointSMPass::Run(PipelineData& data, Ref<Camera> camera) {
		if (shadowMappingShader == nullptr) {
			GS_WARN("PointSMPass quitting, some of the required data wasn't provided (Shader: {})", shadowMappingShader != nullptr);
			return;
		}

		m_workFB->Bind(true);
		glEnable(GL_CULL_FACE);
		glCullFace(GL_FRONT);
	
		PointSMPassData& passData = data.Get(POINT_SM_DATA);
		for (int lightIndex = 0; lightIndex < data.Get(POINT_LIGHTS).size(); lightIndex++) {
			const PointLight& light = data.Get(POINT_LIGHTS)[lightIndex];
			if (!light.castShadow)
				continue;

			unsigned int shadowIndex = passData.shadowData.size();
			passData.shadowData.emplace_back();

			PointShadowLightData& lightData = passData.shadowData[shadowIndex];
			passData.shadowIndices[lightIndex] = shadowIndex;

			lightData.farPlane = 200.0f;

			glm::mat4 projection = glm::perspective(glm::radians(90.0f), 1.0f, 1.0f, lightData.farPlane);
			lightData.lightSpaceTransformations[0] = projection * glm::lookAt(light.position, light.position + glm::vec3(1.0, 0.0, 0.0), glm::vec3(0.0, -1.0, 0.0));
			lightData.lightSpaceTransformations[1] = projection * glm::lookAt(light.position, light.position + glm::vec3(-1.0, 0.0, 0.0), glm::vec3(0.0, -1.0, 0.0));
			lightData.lightSpaceTransformations[2] = projection * glm::lookAt(light.position, light.position + glm::vec3(0.0, 1.0, 0.0), glm::vec3(0.0, 0.0, 1.0));
			lightData.lightSpaceTransformations[3] = projection * glm::lookAt(light.position, light.position + glm::vec3(0.0, -1.0, 0.0), glm::vec3(0.0, 0.0, -1.0));
			lightData.lightSpaceTransformations[4] = projection * glm::lookAt(light.position, light.position + glm::vec3(0.0, 0.0, 1.0), glm::vec3(0.0, -1.0, 0.0));
			lightData.lightSpaceTransformations[5] = projection * glm::lookAt(light.position, light.position + glm::vec3(0.0, 0.0, -1.0), glm::vec3(0.0, -1.0, 0.0));

			shadowMappingShader->Use();
			shadowMappingShader->SetUniformArray("lightSpaceMatrices", lightData.lightSpaceTransformations);
			shadowMappingShader->SetUniform("lightIndex", (int)shadowIndex);
			shadowMappingShader->SetUniform("lightPosition", light.position);
			shadowMappingShader->SetUniform("farPlane", lightData.farPlane);

			for (RenderUnit& item : data.Get(RENDER_LIST)) {
				if ((item.flags & NO_CAST_SHADOW_FLAG) != 0)
					continue;

				shadowMappingShader->SetUniform("model", glm::mat4(item.transformation));
				item.vertexContainer->Draw();
			}
		}

		glDisable(GL_CULL_FACE);
	}

	void PointSMPass::Reset(PipelineData& data) {
		data.GetOrDefault(POINT_SM_DATA).shadowData.clear();

		if (m_workFB == nullptr) {
			m_workFB = MakeRef<FrameBuffer>();

			Ref<TextureCubemapArray> shadowMap = MakeRef<TextureCubemapArray>(POINT_SHADOW_MAP_RESOLUTION, MAX_POINT_LIGHTS, RenderTargetFormat::DEPTH_32F);

			m_workFB->Bind();
			m_workFB->AddAttachment(FBAttachment::DEPTH, shadowMap);

			data.Get(POINT_SM_DATA).shadowMap = shadowMap;
		} else {
			m_workFB->Bind();
			m_workFB->ClearAttachment(FBAttachment::DEPTH, 1.0);
		}
	}

}