#pragma once

#include "Gyros/Render/Model/Material.h"
#include "Gyros/Render/Vertex/VertexContainer.h"
#include "Gyros/Transformation.h"

namespace Gyros {

	class RenderUnit {
	public:
		UUID uuid;

		Ref<VertexContainer> vertexContainer;
		Ref<Material> material;

		Transformation transformation;
		uint64_t flags;

		RenderUnit() = default;
		RenderUnit(const Ref<VertexContainer> vertexContainer, const Ref<Material> material, const Transformation& transformation, uint64_t flags) : vertexContainer(vertexContainer), material(material), transformation(transformation), flags(flags) {}

		RenderUnit(const RenderUnit& other) = default;
		RenderUnit& operator=(const RenderUnit& other) = default;
	};

}