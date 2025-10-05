#pragma once

#include "Gyros/Render/Pipeline/Pipeline.h"
#include "Gyros/Render/Texture/Texture.h"
#include "Gyros/Render/Shader/Shader.h"
#include <array>
#include <unordered_map>

namespace Gyros {

	constexpr unsigned int POINT_SHADOW_MAP_RESOLUTION = 1024;
	constexpr unsigned int MAX_POINT_SHADOW_LIGHTS = 10;

	struct PointShadowLightData {
		std::array<glm::mat4, 6> lightSpaceTransformations;
		float farPlane;
	};

	struct PointSMPassData {
		std::unordered_map<unsigned int, unsigned int> shadowIndices;
		std::vector<PointShadowLightData> shadowData;
		Ref<TextureCubemapArray> shadowMap;
	};

	extern const TypedDataKey<PointSMPassData> POINT_SM_DATA;

	class PointSMPass : public RenderingPass {
	private:
		Ref<FrameBuffer> m_workFB;

	public:
		static Ref<Shader> shadowMappingShader;

		void Run(PipelineData& renderingData, Ref<Camera> camera) override;
		void Reset(PipelineData& renderingData) override;
	};

}
