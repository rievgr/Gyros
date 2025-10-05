#include "Gyros/Render/Pipeline/LightingPass.h"
#include <glm/gtc/matrix_transform.hpp>
#include "Gyros/Render/Pipeline/CascadedSMPass.h"
#include "Gyros/Render/Pipeline/PointSMPass.h"
#include "Gyros/Entity/Component/FlagsComponent.h"
#include <vector>
#include <random>

namespace Gyros {

	const TypedDataKey<Ref<TextureCubemap>> IRRADIANCE_MAP;
	const TypedDataKey<Ref<TextureCubemap>> PREFILTERED_ENVIRONMENT_MAP;

	Ref<Shader> LightingPass::simpleShader;
	Ref<Shader> LightingPass::pbrShader;
	Ref<Texture2D> LightingPass::brdfIntegrationMap;
	Ref<Texture3D> LightingPass::jitteredPCFFilter;

	Ref<Texture3D> GenerateJitteredPCFFilter(unsigned int samplingWindowSize, unsigned int filterSize) {
		std::vector<float> data;
		data.resize(samplingWindowSize * samplingWindowSize * filterSize * filterSize * 2);

		static std::default_random_engine generator;
		static std::uniform_real_distribution<float> distribution(-0.5f, 0.5f);

		for (int TextureX = 0; TextureX < samplingWindowSize; TextureX++) {
			for (int TextureY = 0; TextureY < samplingWindowSize; TextureY++) {

				for (int sampleX = 0; sampleX < filterSize; sampleX++) {
					for (int sampleY = 0; sampleY < filterSize; sampleY++) {
						int TextureZ = sampleX * filterSize + sampleY;

						float x = ((float)sampleX + 0.5f + distribution(generator)) / (float)filterSize;
						float y = ((float)sampleY + 0.5f + distribution(generator)) / (float)filterSize;

						int index = (TextureZ * samplingWindowSize * samplingWindowSize + TextureY * samplingWindowSize + TextureX) * 2;
						data[index] = sqrtf(y) * cosf(2 * glm::pi<float>() * x);
						data[index + 1] = sqrtf(y) * sinf(2 * glm::pi<float>() * x);
					}
				}

			}
		}

		Ref<Texture3D> texture = MakeRef<Texture3D>(samplingWindowSize, samplingWindowSize, filterSize * filterSize, RenderTargetFormat::RGBA_32F);
		texture->Bind();
		texture->UploadData(ImageFormat::RG, PixelDataType::FLOAT, data.data());

		return texture;
	}

	Ref<Shader> LightingPass::SetupSimpleShader(Ref<Camera> camera, const glm::mat4& model) {
		simpleShader->Use();
		simpleShader->SetUniform("cameraView", camera->GetView());
		simpleShader->SetUniform("cameraProjection", camera->GetProjection());
		simpleShader->SetUniform("model", model);
		return simpleShader;
	}

	Ref<Shader> LightingPass::SetupPBRShader(Ref<Camera> camera, PipelineData& data, const glm::mat4& model) {
		pbrShader->Use();
		pbrShader->SetUniform("cameraPosition", camera->GetPosition());
		pbrShader->SetUniform("cameraView", camera->GetView());
		pbrShader->SetUniform("cameraProjection", camera->GetProjection());

		pbrShader->SetUniform("directionalLightAmount", (unsigned int)data.Get(DIRECTIONAL_LIGHTS).size());
		for (int i = 0; i < data.Get(DIRECTIONAL_LIGHTS).size(); i++) {
			pbrShader->SetUniform(std::format("directionalLights[{}].direction", i), data.Get(DIRECTIONAL_LIGHTS)[i].direction);
			pbrShader->SetUniform(std::format("directionalLights[{}].radiance", i), data.Get(DIRECTIONAL_LIGHTS)[i].radiance);

			int shadowIndex = data.Get(CASCADED_SM_DATA).shadowIndices.contains(i) ? data.Get(CASCADED_SM_DATA).shadowIndices.at(i) : -1;
			pbrShader->SetUniform(std::format("directionalLights[{}].shadowIndex", i), shadowIndex);
		}

		for (int i = 0; i < data.Get(CASCADED_SM_DATA).shadowData.size(); i++) {
			pbrShader->SetUniformArray(std::format("cascadedShadowLightData[{}].lightSpaceTransformations", i), data.Get(CASCADED_SM_DATA).shadowData[i].lightSpaceTransformations);
			pbrShader->SetUniformArray(std::format("cascadedShadowLightData[{}].shadowCascadePlaneDistances", i), data.Get(CASCADED_SM_DATA).shadowData[i].shadowCascadePlaneDistances);
		}

		pbrShader->SetUniform("pointLightAmount", (unsigned int)data.Get(POINT_LIGHTS).size());
		for (int i = 0; i < data.Get(POINT_LIGHTS).size(); i++) {
			pbrShader->SetUniform(std::format("pointLights[{}].position", i), data.Get(POINT_LIGHTS)[i].position);
			pbrShader->SetUniform(std::format("pointLights[{}].radiance", i), data.Get(POINT_LIGHTS)[i].radiance);

			int shadowIndex = data.Get(POINT_SM_DATA).shadowIndices.contains(i) ? data.Get(POINT_SM_DATA).shadowIndices.at(i) : -1;
			pbrShader->SetUniform(std::format("pointLights[{}].shadowIndex", i), shadowIndex);

		}

		for (int i = 0; i < data.Get(POINT_SM_DATA).shadowData.size(); i++) {
			pbrShader->SetUniformArray(std::format("pointShadowLightData[{}].lightSpaceTransformations", i), data.Get(POINT_SM_DATA).shadowData[i].lightSpaceTransformations);
			pbrShader->SetUniform(std::format("pointShadowLightData[{}].farPlane", i), data.Get(POINT_SM_DATA).shadowData[i].farPlane);
		}

		pbrShader->SetUniform("model", model);
		pbrShader->SetUniform("normalMatrix", glm::mat3(glm::transpose(glm::inverse(model))));

		pbrShader->SetUniform("irradianceMap", data.Get(IRRADIANCE_MAP));
		pbrShader->SetUniform("prefilteredEnvironmentMap", data.Get(PREFILTERED_ENVIRONMENT_MAP));
		pbrShader->SetUniform("brdfMap", brdfIntegrationMap);
		pbrShader->SetUniform("cascadedShadowMaps", data.Get(CASCADED_SM_DATA).shadowMap);
		pbrShader->SetUniform("pointShadowMaps", data.Get(POINT_SM_DATA).shadowMap);
		pbrShader->SetUniform("jitteredPCFFilter", jitteredPCFFilter);

		//TODO
		pbrShader->SetUniform("prefilteredEnvironmentMapMips", 10u);
		return pbrShader;
	}

	void LightingPass::Run(PipelineData& data, Ref<Camera> camera) {
		if (simpleShader == nullptr || pbrShader == nullptr || brdfIntegrationMap == nullptr) {
			GS_WARN("LightingPass quitting, some of the required data wasn't provided: (SimpleShader: {}, PBRShader: {}, BRDF: {})", 
				simpleShader != nullptr, 
				pbrShader != nullptr, 
				brdfIntegrationMap != nullptr
			);
			return;
		}

		data.Get(INTERMEDIARY_FRAMEBUFFERS).framebuffers[0]->Bind(true);
		data.Get(INTERMEDIARY_FRAMEBUFFERS).lastUsed = 0;

		std::vector<RenderUnit> outlined;
		for (RenderUnit& unit : data.Get(RENDER_LIST)) {
			if (unit.flags & OUTLINE_FLAG) {
				outlined.push_back(unit);
				continue;
			}

			Ref<Material> material = unit.material;
			Ref<Shader> shader;

			if (material->HasValidProperty(SIMPLE_COLOR))
				shader = SetupSimpleShader(camera, unit.transformation);
			else if (material->HasValidProperty(PBR_BASE_COLOR))
				shader = SetupPBRShader(camera, data, unit.transformation);
			
			if (shader == nullptr)
				continue;

			for (const auto& [propertyKey, property] : *material) {
				shader->SetUniform(propertyKey, property);
			}

			unit.vertexContainer->Draw();
		}

		glEnable(GL_STENCIL_TEST);
		glStencilFunc(GL_ALWAYS, 1, 0xFF);
		glStencilOp(GL_REPLACE, GL_REPLACE, GL_REPLACE);
		glStencilMask(0xFF);

		glClearStencil(0x00);
		glClear(GL_STENCIL_BUFFER_BIT);

		for (RenderUnit& unit : outlined) {
			Ref<Material> material = unit.material;
			Ref<Shader> shader;

			if (material->HasValidProperty(SIMPLE_COLOR))
				shader = SetupSimpleShader(camera, unit.transformation);
			else if (material->HasValidProperty(PBR_BASE_COLOR))
				shader = SetupPBRShader(camera, data, unit.transformation);

			if (shader == nullptr)
				continue;

			for (const auto& [propertyKey, property] : *material) {
				shader->SetUniform(propertyKey, property);
			}

			unit.vertexContainer->Draw();
		}

		glStencilFunc(GL_NOTEQUAL, 1, 0xFF);
		glStencilMask(0x00);
		
		glEnable(GL_CULL_FACE);
		glDisable(GL_DEPTH_TEST);
		glCullFace(GL_FRONT);
		glPolygonMode(GL_BACK, GL_LINE);

		glm::vec3 outlineColor = glm::vec3(1, 100.0f/255.0f, 0);
		for (RenderUnit& unit : outlined) {
			SetupSimpleShader(camera, unit.transformation)->SetUniform("u_color", MaterialProperty(outlineColor));
			unit.vertexContainer->Draw();
		}

		glEnable(GL_DEPTH_TEST);
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		glDisable(GL_CULL_FACE);
		glDisable(GL_STENCIL_TEST);
	}
}