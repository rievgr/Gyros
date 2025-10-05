#include "Gyros/Render/Vertex/VertexContainer.h"
#include <glad/glad.h>

namespace Gyros {

	unsigned int GetGLGeometryType(GeometryType type) {
		switch (type) {
		case GeometryType::POINTS: return GL_POINTS;
		case GeometryType::LINES: return GL_LINES;
		case GeometryType::TRIANGLES: return GL_TRIANGLES;
		};

		return 0;
	}

	VertexAttributeLayout& VertexAttributeLayout::PushAttributeFloat(unsigned int amount) {
		return PushAttribute(GL_FLOAT, amount, sizeof(float) * amount);
	}

	VertexAttributeLayout& VertexAttributeLayout::PushAttribute(unsigned int type, unsigned int amount, unsigned int size) {
		attributes.push_back({ type,amount,stride });
		stride += size;
		return *this;
	}

	VertexAttributeLayout& VertexAttributeLayout::SetAttributeEnabled(unsigned int index, bool enabled) {
		attributes[index].enabled = enabled;
		return *this;
	}

	VertexContainer::VertexContainer(GeometryType geometryType) : m_geometryType(geometryType) {
		glGenBuffers(2, m_bufferID.data());
		glGenVertexArrays(1, &m_bufferID[2]);
	}

	VertexContainer::~VertexContainer() {
		glDeleteBuffers(2, m_bufferID.data());
		glDeleteVertexArrays(1, &m_bufferID[2]);
	}

	VertexContainer::VertexContainer(VertexContainer&& other) noexcept {
		memcpy(this, &other, sizeof(VertexContainer));
		memset(other.m_bufferID.data(), 0, 3 * sizeof(int));
	}

	VertexContainer& VertexContainer::operator=(VertexContainer&& other) noexcept {
		memcpy(this, &other, sizeof(VertexContainer));
		memset(other.m_bufferID.data(), 0, 3 * sizeof(int)); 
		return *this;
	}

	void VertexContainer::Bind() {
		glBindVertexArray(m_bufferID[2]);
		glBindBuffer(GL_ARRAY_BUFFER, m_bufferID[0]);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_bufferID[1]);
	}

	void VertexContainer::UploadData(unsigned int size, void* data) {
		Bind();
		glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
	}

	void VertexContainer::UploadIndices(unsigned int amount, unsigned int* indices) {
		Bind();
		m_indicesAmount = amount;
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, amount * sizeof(unsigned int), indices, GL_STATIC_DRAW);
	}

	void VertexContainer::SetLayout(const VertexAttributeLayout& layout) {
		Bind();
		for (int i = 0; i < layout.attributes.size(); i++) {
			const VertexAttribute& attribute = layout.attributes[i];
			glVertexAttribPointer(i, attribute.amount, attribute.type, false, layout.stride, (void*)attribute.offset);

			if (attribute.enabled) {
				glEnableVertexAttribArray(i);
			} else {
				glad_glDisableVertexAttribArray(i);
			}
		}
	}

	void VertexContainer::Draw() {
		Bind();
		glDrawElements(GetGLGeometryType(m_geometryType), GetIndicesAmount(), GL_UNSIGNED_INT, 0);
	}
}