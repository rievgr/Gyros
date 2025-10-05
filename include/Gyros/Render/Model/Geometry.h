#pragma once

#include "Gyros/Render/Vertex/VertexContainer.h"
#include "Gyros/Asset/Asset.h"
#include <vector>

namespace Gyros {

	class Geometry : public Asset {
	public:
		std::vector<Ref<VertexContainer>> vertexContainers;
	public:
		Geometry(AssetHandle handle = INVALID_ASSET) : Asset(typeid(Geometry), handle) {}

		Geometry(Geometry&& other) noexcept = default;
		Geometry& operator=(Geometry&& other) noexcept = default;

		void Draw() {
			for (Ref<VertexContainer> container : vertexContainers)
				container->Draw();
		}

		const Ref<VertexContainer>& operator[](size_t index) const {
			return vertexContainers[index];
		}

		Ref<VertexContainer>& operator[](size_t index) {
			return vertexContainers[index];
		}
	};
}