#include "Gyros/Render/Pipeline/CascadedSMPass.h"
#include "Gyros/Render/Lighting.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glad/glad.h>

namespace Gyros {

	const TypedDataKey<CascadedSMPassData> CASCADED_SM_DATA;

	Ref<Shader> CascadedSMPass::shadowMappingShader;

	static std::pair<glm::mat4, float> GenerateLightSpaceTransformation(const glm::mat4& cameraTransformation, const glm::vec3& lightDirection, float diameterMultipler, float zMultiplier, unsigned int shadowMapResolution) {
		glm::mat4 inverseCameraTransformation = glm::inverse(cameraTransformation);

		glm::vec3 frustumCenter = glm::vec3(0, 0, 0);
		glm::vec3 frustumCorners[8] = {
			glm::vec3(-1,-1,-1), //LEFT BOTTOM NEAR
			glm::vec3(-1,-1,1), //LEFT BOTTOM FAR
			glm::vec3(-1,1,-1), //LEFT TOP NEAR 0 2
			glm::vec3(-1,1,1), //LEFT TOP FAR
			glm::vec3(1,-1,-1), //RIGHT BOTTOM NEAR
			glm::vec3(1,-1,1), //RIGHT BOTTOM FAR 6 5
			glm::vec3(1,1,-1), //RIGHT TOP NEAR
			glm::vec3(1,1,1) //RIGHT TOP FAR
		};

		for (int i = 0; i < 8; i++) {
			glm::vec4 cornerHomogeneous = inverseCameraTransformation * glm::vec4(frustumCorners[i], 1.0);
			frustumCorners[i] = glm::vec3(cornerHomogeneous) / cornerHomogeneous.w;

			frustumCenter += frustumCorners[i] / 8.0f;
		}

		float diameter = diameterMultipler * glm::length(frustumCorners[0] - frustumCorners[7]);
		float texelsPerUnit = (float)shadowMapResolution / diameter;

		glm::mat3 lightOrientation = glm::lookAt(glm::vec3(0, 0, 0), lightDirection, glm::vec3(0, 1, 0));

		frustumCenter = lightOrientation * frustumCenter;
		frustumCenter.x = std::floor(frustumCenter.x * texelsPerUnit) / texelsPerUnit;
		frustumCenter.y = std::floor(frustumCenter.y * texelsPerUnit) / texelsPerUnit;
		frustumCenter.z = std::floor(frustumCenter.z * texelsPerUnit) / texelsPerUnit;
		frustumCenter = glm::inverse(lightOrientation) * frustumCenter;

		glm::mat4 lightView = glm::lookAt(frustumCenter - (lightDirection * diameter), frustumCenter, glm::vec3(0, 1, 0));

		float radius = diameter / 2.0f;
		glm::mat4 lightProjection = glm::ortho(-radius, radius, -radius, radius, -radius * zMultiplier, radius * zMultiplier);
		
		return std::make_pair(lightProjection * lightView, 2*diameter);
	}

	void CascadedSMPass::Run(PipelineData& data, Ref<Camera> camera) {
		if (shadowMappingShader == nullptr) {
			GS_WARN("CascadedSMPass quitting, some of the required data wasn't provided (Shader: {})", shadowMappingShader != nullptr);
			return;
		}

		//z_proj = -2/(far-near) * z -(far+near)/(far-near) => z = (far-near) * (z_proj + (far+near)/(far-near)) / (-2)

		m_workFB->Bind(true);
		glEnable(GL_CULL_FACE);
		glCullFace(GL_FRONT);

		CascadedSMPassData& passData = data.Get(CASCADED_SM_DATA);
		for (int lightIndex = 0; lightIndex < data.Get(DIRECTIONAL_LIGHTS).size(); lightIndex++) {
			const DirectionalLight& light = data.Get(DIRECTIONAL_LIGHTS)[lightIndex];
			if (!light.castShadow)
				continue;

			unsigned int index = passData.shadowData.size();
			passData.shadowData.emplace_back();

			CascadedShadowLightData& lightData = passData.shadowData[index];
			passData.shadowIndices[lightIndex] = index;

			for (int i = 0; i < SHADOW_CASCADES; i++) {
				float near = (i == 0) ? camera->nearPlane : camera->farPlane * CASCADED_SHADOW_MAP_CASCADE_SPLIT[i - 1];
				float far = camera->farPlane * CASCADED_SHADOW_MAP_CASCADE_SPLIT[i];

				glm::mat4 cameraProjection = glm::perspective(camera->verticalFov, camera->aspectRatio, near, far);
				lightData.shadowCascadePlaneDistances[i] = far;

				auto result = GenerateLightSpaceTransformation(cameraProjection * camera->GetView(), light.direction, CASCADED_SHADOW_MAP_DIAMETER_MULTIPLIER, CASCADED_SHADOW_MAP_Z_MULTIPLIER, CASCADED_SHADOW_MAP_RESOLUTION);
				lightData.lightSpaceTransformations[i] = result.first;
				lightData.shadowCascadePlaneSizes[i] = result.second;
			}

			shadowMappingShader->Use();

			shadowMappingShader->SetUniformArray("lightSpaceMatrices", lightData.lightSpaceTransformations);
			shadowMappingShader->SetUniform("lightIndex", (int)index);

			for (RenderUnit& item : data.Get(RENDER_LIST)) {
				shadowMappingShader->SetUniform("model", glm::mat4(item.transformation));
				item.vertexContainer->Draw();
			}
		}

		glDisable(GL_CULL_FACE);
	}

	void CascadedSMPass::Reset(PipelineData& data) {
		data.GetOrDefault(CASCADED_SM_DATA).shadowData.clear();

		if (m_workFB == nullptr) {
			m_workFB = MakeRef<FrameBuffer>();

			Ref<Texture2DArray> shadowMap = MakeRef<Texture2DArray>(CASCADED_SHADOW_MAP_RESOLUTION, CASCADED_SHADOW_MAP_RESOLUTION, MAX_CASCADE_SHADOW_LIGHTS * SHADOW_CASCADES, RenderTargetFormat::DEPTH_32F);
			shadowMap->Bind();
			shadowMap->SetParameter(GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
			shadowMap->SetParameter(GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
			shadowMap->SetParameter(GL_TEXTURE_WRAP_R, GL_CLAMP_TO_BORDER);

			float border[4] = { 1.0,0,0,0 };
			shadowMap->SetParameter(GL_TEXTURE_BORDER_COLOR, border);

			m_workFB->Bind();
			m_workFB->AddAttachment(FBAttachment::DEPTH, shadowMap);

			data.Get(CASCADED_SM_DATA).shadowMap = shadowMap;
		} else {
			m_workFB->Bind();
			m_workFB->ClearAttachment(FBAttachment::DEPTH, 1.0);
		}
	}
}