#pragma once

#include "Gyros/Render/Pipeline/Pipeline.h"
#include "Gyros/Render/Texture/Texture.h"
#include "Gyros/Render/Shader/Shader.h"
#include <array>
#include <unordered_map>

namespace Gyros {

	constexpr unsigned int SHADOW_CASCADES = 4;
	constexpr unsigned int MAX_CASCADE_SHADOW_LIGHTS = 5;

	constexpr unsigned int CASCADED_SHADOW_MAP_RESOLUTION = 512;
	constexpr float CASCADED_SHADOW_MAP_DIAMETER_MULTIPLIER = 2.0f;
	constexpr float CASCADED_SHADOW_MAP_Z_MULTIPLIER = 20.0f;
	constexpr float CASCADED_SHADOW_MAP_CASCADE_SPLIT[SHADOW_CASCADES] = { 0.1, 0.2, 0.4, 1.0 };

	struct CascadedShadowLightData {
		std::array<glm::mat4, SHADOW_CASCADES> lightSpaceTransformations;
		std::array<float, SHADOW_CASCADES> shadowCascadePlaneDistances;
		std::array<float, SHADOW_CASCADES> shadowCascadePlaneSizes;
	};

	struct CascadedSMPassData {
		std::unordered_map<unsigned int, unsigned int> shadowIndices;
		std::vector<CascadedShadowLightData> shadowData;
		Ref<Texture2DArray> shadowMap;
	};

	extern const TypedDataKey<CascadedSMPassData> CASCADED_SM_DATA;

	class CascadedSMPass : public RenderingPass {
	private:
		Ref<FrameBuffer> m_workFB;

	public:
		static Ref<Shader> shadowMappingShader;

		void Run(PipelineData& renderingData, Ref<Camera> camera) override;
		void Reset(PipelineData& renderingData) override;
	};

}