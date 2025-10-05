#include <glad/glad.h>
#include "Gyros/Render/Texture/Texture.h"
#include "Gyros/common.h"

namespace Gyros {

	static unsigned int GetGLType(AssetType textureType) {
		if (textureType == AssetType(typeid(Texture2D))) return GL_TEXTURE_2D;
		if (textureType == AssetType(typeid(Texture2DArray))) return GL_TEXTURE_2D_ARRAY;
		if (textureType == AssetType(typeid(Texture3D))) return GL_TEXTURE_3D;
		if (textureType == AssetType(typeid(TextureCubemap))) return GL_TEXTURE_CUBE_MAP;
		if (textureType == AssetType(typeid(TextureCubemapArray))) return GL_TEXTURE_CUBE_MAP_ARRAY;

		GS_ASSERT_MESSAGE(false, "Invalid texture type");
		return 0;
	}

	unsigned int GetMaxTextureSlot() {
		return 31;
	}

	Texture::Texture(AssetType type, glm::uvec2 size, RenderTargetFormat internalFormat, unsigned int id, AssetHandle handle) : m_id(id), m_size(size), Asset(type, handle), m_internalFormat(internalFormat) {
	}

	Texture::Texture(AssetType type, unsigned int width, unsigned int height, RenderTargetFormat internalFormat, AssetHandle handle) : m_size(width, height), Asset(type, handle), m_internalFormat(internalFormat) {
		glGenTextures(1, &m_id);
	}

	Texture::~Texture() {
		glDeleteTextures(1, &m_id);
	}

	void Texture::Attach(unsigned int attachment, unsigned int mip) {
		glFramebufferTexture(GL_FRAMEBUFFER, attachment, m_id, mip);
	}

	void Texture::SetParameter(unsigned int parameter, unsigned int value) {
		Bind();
		glTexParameteri(GetGLType(m_type), parameter, value);
	}

	void Texture::SetParameter(unsigned int parameter, float* value) {
		Bind();
		glTexParameterfv(GetGLType(m_type), parameter, value);
	}

	void Texture::Bind(unsigned int slot) {
		THROW_IF(slot >= GetMaxTextureSlot());
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GetGLType(m_type), m_id);
	}

	void Texture::Bind() {
		glActiveTexture(GL_TEXTURE0 + GetMaxTextureSlot());
		glBindTexture(GetGLType(m_type), m_id);
	}

	//TEXTURE 2D ---------------------------------------------------------------------------

	Texture2D::Texture2D(unsigned int width, unsigned int height, RenderTargetFormat internalFormat, unsigned int mips, AssetHandle handle) : Texture(AssetType(typeid(Texture2D)), width, height, internalFormat, handle) {
		Bind();
		glTexStorage2D(GL_TEXTURE_2D, mips, GetGLRenderTargetFormat(internalFormat), width, height);
		SetParameter(GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		SetParameter(GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	}

	Texture2D::Texture2D(Texture2D&& other) noexcept : Texture(AssetType(typeid(Texture2D)), other.m_size, other.m_internalFormat, other.m_id, other.m_handle) {
		other.m_id = 0;
	}

	Texture2D& Texture2D::operator=(Texture2D&& other) noexcept {
		memcpy(this, &other, sizeof(Texture2D));
		other.m_id = 0;

		return *this;
	}

	void Texture2D::UploadData(ImageFormat format, PixelDataType pixelDataType, void* data) {
		Bind();
		glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, m_size.x, m_size.y, GetGLImageFormat(format), GetGLPixelDataType(pixelDataType), data);
	}

	//TEXTURE 2D ARRAY ----------------------------------------------------------------------

	Texture2DArray::Texture2DArray(unsigned int width, unsigned int height, unsigned int layers, RenderTargetFormat internalFormat, unsigned int mips, AssetHandle handle) : Texture(AssetType(typeid(Texture2DArray)), width, height, internalFormat, handle), m_layers(layers) {
		Bind();
		glTexStorage3D(GL_TEXTURE_2D_ARRAY, mips, GetGLRenderTargetFormat(internalFormat), width, height, layers);
		SetParameter(GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		SetParameter(GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	}

	Texture2DArray::Texture2DArray(Texture2DArray&& other) noexcept : Texture(AssetType(typeid(Texture2DArray)), other.m_size, other.m_internalFormat, other.m_id, other.m_handle) {
		m_layers = other.m_layers;
		other.m_id = 0;
	}

	Texture2DArray& Texture2DArray::operator=(Texture2DArray&& other) noexcept {
		memcpy(this, &other, sizeof(Texture2DArray));
		other.m_id = 0;

		return *this;
	}

	void Texture2DArray::UploadData(ImageFormat format, PixelDataType pixelDataType, void* data) {
		Bind();
		glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, 0, m_size.x, m_size.y, m_layers, GetGLImageFormat(format), GetGLPixelDataType(pixelDataType), data);
	}

	void Texture2DArray::UploadDataLayer(unsigned int layer, ImageFormat format, PixelDataType pixelDataType, void* data) {
		Bind();
		glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, layer, m_size.x, m_size.y, 1, GetGLImageFormat(format), GetGLPixelDataType(pixelDataType), data);
	}

	//TEXTURE 3D ------------------------------------------------------------------------------

	Texture3D::Texture3D(unsigned int width, unsigned int height, unsigned int depth, RenderTargetFormat internalFormat, unsigned int mips, AssetHandle handle) : Texture(AssetType(typeid(Texture3D)), width, height, internalFormat, handle), m_depth(depth) {
		Bind();
		glTexStorage3D(GL_TEXTURE_3D, mips, GetGLRenderTargetFormat(internalFormat), width, height, depth);
		SetParameter(GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		SetParameter(GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	}

	Texture3D::Texture3D(Texture3D&& other) noexcept : Texture(AssetType(typeid(Texture3D)), other.m_size, other.m_internalFormat, other.m_id, other.m_handle) {
		m_depth = other.m_depth;
		other.m_id = 0;
	}

	Texture3D& Texture3D::operator=(Texture3D&& other) noexcept {
		memcpy(this, &other, sizeof(Texture3D));
		other.m_id = 0;

		return *this;
	}

	void Texture3D::UploadData(ImageFormat format, PixelDataType pixelDataType, void* data) {
		Bind();
		glTexSubImage3D(GL_TEXTURE_3D, 0, 0, 0, 0, m_size.x, m_size.y, m_depth, GetGLImageFormat(format), GetGLPixelDataType(pixelDataType), data);
	}

	// TEXTURE CUBEMAP ------------------------------------------------------------------------

	TextureCubemap::TextureCubemap(unsigned int resolution, RenderTargetFormat internalFormat, unsigned int mips, AssetHandle handle) : Texture(AssetType(typeid(TextureCubemap)), resolution, resolution, internalFormat, handle) {
		Bind();
		glTexStorage2D(GL_TEXTURE_CUBE_MAP, mips, GetGLRenderTargetFormat(internalFormat), resolution, resolution);
		SetParameter(GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		SetParameter(GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	}

	TextureCubemap::TextureCubemap(TextureCubemap&& other) noexcept : Texture(AssetType(typeid(TextureCubemap)), other.m_size, other.m_internalFormat, other.m_id, other.m_handle) {
		other.m_id = 0;
	}

	TextureCubemap& TextureCubemap::operator=(TextureCubemap&& other) noexcept {
		memcpy(this, &other, sizeof(TextureCubemap));
		other.m_id = 0;

		return *this;
	}

	void TextureCubemap::UploadFaceData(unsigned int face, ImageFormat format, PixelDataType pixelDataType, void* data) {
		Bind();
		glTexSubImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + face, 0, 0, 0, m_size.x, m_size.y, GetGLImageFormat(format), GetGLPixelDataType(pixelDataType), data);
	}

	// TEXTURE CUBEMAP ARRAY --------------------------------------------------------------------

	TextureCubemapArray::TextureCubemapArray(unsigned int resolution, unsigned int layers, RenderTargetFormat internalFormat, unsigned int mips, AssetHandle handle) : Texture(AssetType(typeid(TextureCubemapArray)), resolution, resolution, internalFormat, handle), m_layers(layers) {
		Bind();
		glTexStorage3D(GL_TEXTURE_CUBE_MAP_ARRAY, mips, GetGLRenderTargetFormat(internalFormat), resolution, resolution, layers * 6);
		SetParameter(GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		SetParameter(GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	}

	TextureCubemapArray::TextureCubemapArray(TextureCubemapArray&& other) noexcept : Texture(AssetType(typeid(TextureCubemapArray)), other.m_size, other.m_internalFormat, other.m_id, other.m_handle) {
		m_layers = other.m_layers;
		other.m_id = 0;
	}

	TextureCubemapArray& TextureCubemapArray::operator=(TextureCubemapArray&& other) noexcept {
		memcpy(this, &other, sizeof(TextureCubemap));
		other.m_id = 0;

		return *this;
	}
}