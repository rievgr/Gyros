#pragma once

#include "Gyros/Render/Pipeline/Pipeline.h"
#include <glad/glad.h>

namespace Gyros {

	inline const TypedDataKey<Ref<FrameBuffer>> PIXEL_PICKING_FRAMEBUFFER;

	class PixelPickingPass : public RenderingPass {
	public:
		static Ref<Shader> pixelPickingShader;
	public:
		void Run(PipelineData& data, Ref<Camera> camera) override;
		void Reset(PipelineData& data) override;
	};

	/// <summary>
	/// 
	/// </summary>
	/// <param name="data">The pipelines data</param>
	/// <param name="coordinates">X : [0, width-1] (left to right), Y : [0, height - 1] (bottom to top)</param>
	/// <returns>The UUID stored there, or INVALID_UUID if none</returns>
	UUID SamplePixelPickingResults(PipelineData& data, glm::uvec2 coordinates);
}