//Wrapper which contains a VBO, VAO, EBO. Essentially a geometry container.

#pragma once

#include <vector>
#include <array>

namespace Gyros {

	enum class GeometryType {
		POINTS, LINES, TRIANGLES
	};

	unsigned int GetGLGeometryType(GeometryType);

	struct VertexAttribute {
		unsigned int type;
		unsigned int amount;
		unsigned int offset;
		bool enabled = true;
	};

	class VertexAttributeLayout {
		friend class VertexContainer;
	private:
		std::vector<VertexAttribute> attributes;
		unsigned int stride = 0;
	public:
		
		VertexAttributeLayout& PushAttributeFloat(unsigned int amount);

		VertexAttributeLayout& PushAttribute(unsigned int type, unsigned int amount, unsigned int stride);
		VertexAttributeLayout& SetAttributeEnabled(unsigned int index, bool enabled);
	};

	class VertexContainer {
	private:
		std::array<unsigned int, 3> m_bufferID;
		GeometryType m_geometryType;

		unsigned int m_indicesAmount = 0;
	public:
		VertexContainer(GeometryType geometryType = GeometryType::TRIANGLES);
		~VertexContainer();

		VertexContainer(VertexContainer&& other) noexcept;
		VertexContainer& operator=(VertexContainer&& other) noexcept;

		GeometryType GetGeometryType() { return m_geometryType; }
		unsigned int GetIndicesAmount() { return m_indicesAmount; }

		void Bind();

		void UploadData(unsigned int size, void* data);
		void UploadIndices(unsigned int amoumt, unsigned int* indices);
		void SetLayout(const VertexAttributeLayout& layout);

		void Draw();
	};
}