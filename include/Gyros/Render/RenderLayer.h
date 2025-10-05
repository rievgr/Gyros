#pragma once

#include "Gyros/Window/Layer/Layer.h"
#include "Gyros/Render/Pipeline/Pipeline.h"

namespace Gyros {

	class RenderingLayer : public Layer {
	public:
		Ref<RenderingPipeline> pipeline;
		Ref<Camera> camera;

		RenderingLayer(Ref<RenderingPipeline> pipeline, Ref<Camera> camera) : pipeline(pipeline), camera(camera) {}

		void OnFrameStart() override {
			pipeline->Reset();
		}

		void OnFrameEnd() override {
			pipeline->Run(camera);
		}
	};
}