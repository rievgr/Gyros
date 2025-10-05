/*

FrameBuffer wrapper, provides enums for some opengl framebuffer and attachment properties.
Also includes some functionality which isn't strictly related to framebuffers, such as state updating when binding framebuffer (enables/disables depth & stencil testing if the framebuffer 
has/doesnt have a depth & stencil buffer, updates the draw attachments...

The default FB (id = 0), is specially handled as it doesn't support attachments, (Get/Add/Remove)Attachment will fail an assertion.

*/
#pragma once

#include <array>
#include <glm/glm.hpp>
#include <utility>
#include "Gyros/common.h"

namespace Gyros {

	enum class RenderTargetFormat {
		RGBA_32F, RGBA_8, RGBA_32UI, 
		RGB_32F, RGB_8, RGB_32UI,
		RG_32F, RG_8, RG_32UI,
		R_32F, R_8, R_32UI,
		DEPTH_32F,
		DEPTH_16,
		DEPTH24_STENCIL8,
		DEPTH32F_STENCIL8
	};

	enum class ImageFormat {
		RGBA, RGB, RG, R, DEPTH
	};

	enum class PixelDataType {
		UNSIGNED_BYTE, FLOAT, UNSIGNED_INT
	};

	unsigned int GetGLRenderTargetFormat(RenderTargetFormat);
	unsigned int GetGLImageFormat(ImageFormat);
	unsigned int GetGLPixelDataType(PixelDataType);

	class RenderTarget {
		friend class FrameBuffer;
	protected:
		virtual void Attach(unsigned int attachment_gl, unsigned int mip) = 0;

	public:
		virtual ~RenderTarget() = default;
		virtual glm::uvec2 GetSize() const = 0;
	};

	enum class FBAttachment {
		COLOR_0, COLOR_1, COLOR_2, COLOR_3, COLOR_4, COLOR_5, COLOR_6, COLOR_7,
		STENCIL,
		DEPTH
	};

	unsigned int GetGLAttachment(FBAttachment);

	class FrameBuffer  {
	private:
		static unsigned int s_boundFramebufferID;

		unsigned int m_id;
		std::array<std::pair<Ref<RenderTarget>, unsigned int>, 10> m_attachments;

		FrameBuffer(unsigned int id);
	public:
		FrameBuffer();
		~FrameBuffer();

		FrameBuffer(const FrameBuffer& other) = delete;
		FrameBuffer& operator=(const FrameBuffer& other) = delete;

		unsigned int GetID() const { return m_id; }

		glm::uvec2 GetPrefferedViewport() const;

		Ref<RenderTarget> GetAttachment(FBAttachment attachment) const;
		void AddAttachment(FBAttachment attachment, Ref<RenderTarget> target, unsigned int mip = 0);
		void RemoveAttachment(FBAttachment attachment);

		void ClearAttachment(FBAttachment attachment, glm::vec4 value);
		void ClearAttachment(FBAttachment attachment, float value);

		void UpdateState();

		bool IsComplete() const;
		void Bind(bool updateState = false);

		static Ref<FrameBuffer> GetDefault();
	};
}