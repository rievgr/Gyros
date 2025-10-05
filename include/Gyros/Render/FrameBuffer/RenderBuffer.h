//RenderBuffer wrapper, very rarely used (most attachments are textures) still added for completeness.

#pragma once

#include "Gyros/Render/FrameBuffer/FrameBuffer.h"
#include <glad/glad.h>

namespace Gyros {

	class RenderBuffer : public Resource, public RenderTarget {
	private:
		glm::uvec2 m_size;
	protected:
		virtual void Attach(unsigned int attachment_gl, unsigned int) {
			glFramebufferRenderbuffer(GL_FRAMEBUFFER, attachment_gl, GL_RENDERBUFFER, m_resourceID);
		}

	public:
		RenderBuffer(unsigned int width, unsigned int height, unsigned int internalFormat) : Resource(ResourceType::RENDERBUFFER), m_size(width, height) {
			glGenRenderbuffers(1, &m_resourceID);

			Bind();
			glRenderbufferStorage(GL_RENDERBUFFER, internalFormat, width, height);
		}

		void Bind() const {
			glBindRenderbuffer(GL_RENDERBUFFER, m_resourceID);
			BindResource();
		}

		glm::uvec2 GetSize() const {
			return m_size;
		}
	};

}