#pragma once

#include "Gyros/Render/Pipeline/PixelPickingPass.h"
#include <glad/glad.h>

namespace Gyros {

	Ref<Shader> PixelPickingPass::pixelPickingShader;

	void PixelPickingPass::Run(PipelineData& data, Ref<Camera> camera) {
		if (pixelPickingShader == nullptr) {
			GS_WARN("PixelPicking pass quiting, the required shader wasn't provided");
			return;
		}

		data.Get(PIXEL_PICKING_FRAMEBUFFER)->Bind(true);
		data.Get(PIXEL_PICKING_FRAMEBUFFER)->ClearAttachment(FBAttachment::COLOR_0, glm::vec4(1, 1, 0, 1));
		pixelPickingShader->Use();
		pixelPickingShader->SetUniform("cameraView", camera->GetView());
		pixelPickingShader->SetUniform("cameraProjection", camera->GetProjection());

		for (const RenderUnit& unit : data.Get(RENDER_LIST)) {
			pixelPickingShader->SetUniform("model", (glm::mat4)unit.transformation);

			uint64_t fullUUID = unit.uuid;
			uint32_t lsb = fullUUID & 0xffffffff;
			uint32_t msb = fullUUID >> 32;

			pixelPickingShader->SetUniform("u_red", lsb);
			pixelPickingShader->SetUniform("u_green", msb);

			//unit.vertexContainer->Draw();
		}
	}

	void PixelPickingPass::Reset(PipelineData& data) {
		if (!data.Contains(PIXEL_PICKING_FRAMEBUFFER))
			data.Set(PIXEL_PICKING_FRAMEBUFFER, MakeRef<FrameBuffer>());

		Ref<FrameBuffer> workFB = data.Get(PIXEL_PICKING_FRAMEBUFFER);
		glm::uvec2 inputSize = data.Get(INTERMEDIARY_FRAMEBUFFERS).framebuffers[data.Get(INTERMEDIARY_FRAMEBUFFERS).lastUsed]->GetPrefferedViewport();
		glm::uvec2 workFBSize = workFB->GetPrefferedViewport();

		if (inputSize != workFBSize) {
			Ref<Texture2D> outputTexture = MakeRef<Texture2D>(inputSize.x, inputSize.y, RenderTargetFormat::RG_32UI);
			workFB->Bind();
			workFB->AddAttachment(FBAttachment::COLOR_0, outputTexture);
		}
	}

	UUID SamplePixelPickingResults(PipelineData& data, glm::uvec2 coordinates) {
		data.Get(PIXEL_PICKING_FRAMEBUFFER)->Bind(true);
		coordinates.y -= data.Get(PIXEL_PICKING_FRAMEBUFFER)->GetPrefferedViewport().y;

		uint32_t pixels[2];
		glReadPixels(coordinates.x, coordinates.y, 1, 1, GL_RG_INTEGER, GL_UNSIGNED_INT, pixels);
		return ((uint64_t)pixels[1] << 32) + pixels[0];
	}
}