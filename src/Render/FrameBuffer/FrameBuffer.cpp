#include "Gyros/Render/FrameBuffer/FrameBuffer.h"
#include "Gyros/common.h"
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

#include "Gyros/Window/Window.h"

namespace Gyros {

	unsigned int GetGLRenderTargetFormat(RenderTargetFormat format) {
		switch (format) {
		case RenderTargetFormat::RGBA_32F: return GL_RGBA32F;
		case RenderTargetFormat::RGBA_8: return GL_RGBA8;
		case RenderTargetFormat::RGBA_32UI: return GL_RGBA32UI;
		case RenderTargetFormat::RGB_32F: return GL_RGB32F;
		case RenderTargetFormat::RGB_8: return GL_RGB8;
		case RenderTargetFormat::RGB_32UI: return GL_RGB32UI;
		case RenderTargetFormat::RG_32F: return GL_RG32F;
		case RenderTargetFormat::RG_8: return GL_RG8;
		case RenderTargetFormat::RG_32UI: return GL_RG32UI;
		case RenderTargetFormat::R_32F: return GL_R32F;
		case RenderTargetFormat::R_8: return GL_R8;
		case RenderTargetFormat::R_32UI: return GL_R32UI;
		case RenderTargetFormat::DEPTH_32F: return GL_DEPTH_COMPONENT32F;
		case RenderTargetFormat::DEPTH_16: return GL_DEPTH_COMPONENT16;
		case RenderTargetFormat::DEPTH24_STENCIL8: return GL_DEPTH24_STENCIL8;
		case RenderTargetFormat::DEPTH32F_STENCIL8: return GL_DEPTH32F_STENCIL8;
		};

		return 0;
	}
	unsigned int GetGLImageFormat(ImageFormat channelsFormat) {
		switch (channelsFormat) {
		case ImageFormat::RGBA: return GL_RGBA;
		case ImageFormat::RGB: return GL_RGB;
		case ImageFormat::RG: return GL_RG;
		case ImageFormat::R: return GL_RED;
		case ImageFormat::DEPTH: return GL_DEPTH;
		};

		return 0;
	}

	unsigned int GetGLPixelDataType(PixelDataType pixelDataType) {
		switch (pixelDataType) {
		case PixelDataType::FLOAT: return GL_FLOAT;
		case PixelDataType::UNSIGNED_BYTE: return GL_UNSIGNED_BYTE;
		case PixelDataType::UNSIGNED_INT: return GL_UNSIGNED_INT;
		};

		return 0;
	}

	unsigned int GetGLAttachment(FBAttachment attachment) {
		switch (attachment) {
		case FBAttachment::STENCIL: return GL_STENCIL_ATTACHMENT;
		case FBAttachment::DEPTH: return GL_DEPTH_ATTACHMENT;
		};

		return GL_COLOR_ATTACHMENT0 + (int)attachment;
	}

	unsigned int GetGLBuffer(FBAttachment attachment) {
		switch (attachment) {
		case FBAttachment::STENCIL: return GL_STENCIL;
		case FBAttachment::DEPTH: return GL_DEPTH;
		};

		return GL_COLOR;
	}

	unsigned int FrameBuffer::s_boundFramebufferID = 0;

	FrameBuffer::FrameBuffer(unsigned int id) : m_id(id) {}
	FrameBuffer::FrameBuffer() {
		glGenFramebuffers(1, &m_id);
	}

	FrameBuffer::~FrameBuffer() {
		glDeleteFramebuffers(1, &m_id);
	}

	Ref<RenderTarget> FrameBuffer::GetAttachment(FBAttachment attachment) const {
		GS_ASSERT(m_id != 0);
		return m_attachments[(int)attachment].first;
	}

	void FrameBuffer::AddAttachment(FBAttachment attachment, Ref<RenderTarget> target, unsigned int mip) {
		GS_ASSERT(m_id != 0);
		GS_ASSERT(s_boundFramebufferID == m_id);

		target->Attach(GetGLAttachment(attachment), mip);
		m_attachments[(size_t)attachment].first = target;
		m_attachments[(size_t)attachment].second = mip;
	}

	void FrameBuffer::RemoveAttachment(FBAttachment attachment) {
		GS_ASSERT(m_id != 0);
		GS_ASSERT(s_boundFramebufferID == m_id);

		m_attachments[(size_t)attachment].first = nullptr;
		glFramebufferTexture(GL_FRAMEBUFFER, GetGLAttachment(attachment), GL_NONE, 0);
	}

	void FrameBuffer::ClearAttachment(FBAttachment attachment, glm::vec4 value) {
		GS_ASSERT(s_boundFramebufferID == m_id);
		unsigned int buffer = GetGLBuffer(attachment);

		if (buffer == GL_STENCIL) {
			int firstValue = (int)value.x;
			glClearBufferiv(buffer, 0, &firstValue);
		} else {
			glClearBufferfv(buffer, buffer == GL_COLOR ? (int)attachment : 0, glm::value_ptr(value));
		}
	}

	void FrameBuffer::ClearAttachment(FBAttachment attachment, float value) {
		ClearAttachment(attachment, glm::vec4(value));
	}

	bool FrameBuffer::IsComplete() const {
		GS_ASSERT(s_boundFramebufferID == m_id);
		return glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
	}

	glm::uvec2 FrameBuffer::GetPrefferedViewport() const {
		if (m_id == 0)
			return Window::GetCurrent().GetSize();

		for (const std::pair<Ref<RenderTarget>, unsigned int>& target : m_attachments) {
			if (target.first != nullptr)
				return glm::uvec2(glm::vec2(target.first->GetSize()) * std::powf(2.0f, -((float)target.second)));
		}

		return glm::uvec2(0, 0);
	}

	void FrameBuffer::UpdateState() {
		if (m_id == 0) {
			glEnable(GL_DEPTH_TEST);
		} else {
#if 0
			if (GetAttachment(FBAttachment::STENCIL) == nullptr) glDisable(GL_STENCIL_TEST);
			else glEnable(GL_STENCIL_TEST);
#endif

			if (GetAttachment(FBAttachment::DEPTH) == nullptr) glDisable(GL_DEPTH_TEST);
			else glEnable(GL_DEPTH_TEST);

			std::vector<GLenum> drawBuffers;
			for (int i = 0; i < 8; i++) {
				if (m_attachments[i].first != nullptr)
					drawBuffers.push_back(GL_COLOR_ATTACHMENT0 + i);
			}

			if (!drawBuffers.empty()) {
				glReadBuffer(drawBuffers[0]);
				glDrawBuffers(drawBuffers.size(), drawBuffers.data());
			} else {
				glDrawBuffer(GL_NONE);
				glReadBuffer(GL_NONE);
			}
		}

		glm::uvec2 size = GetPrefferedViewport();
		glViewport(0, 0, size.x, size.y);
	}

	void FrameBuffer::Bind(bool updateState) {
		glBindFramebuffer(GL_FRAMEBUFFER, m_id);
		s_boundFramebufferID = m_id;

		if (updateState)
			UpdateState();
	}

	std::shared_ptr<FrameBuffer> FrameBuffer::GetDefault() {
		static std::shared_ptr<FrameBuffer> defaultFB = std::shared_ptr<FrameBuffer>(new FrameBuffer(0));
		return defaultFB;
	}
}