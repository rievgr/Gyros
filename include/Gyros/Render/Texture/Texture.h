//Wrappers around various OpenGL textures.
//All wrappers internally contain a texture id which they manage through RAII. They provide move semantics that transfer that ID to another instance.

#pragma once

#include "Gyros/Render/FrameBuffer/FrameBuffer.h"
#include "Gyros/Asset/Asset.h"
#include "Gyros/Render/Shader/Shader.h"

namespace Gyros {

	unsigned int GetMaxTextureSlot();

	//TEXTURE ------------------------------------------------------------------------------
	//Base class for all textures

	class Texture : public RenderTarget, public Asset {
	protected:
		unsigned int m_id;

		glm::uvec2 m_size;
		RenderTargetFormat m_internalFormat;

		Texture(AssetType type, glm::uvec2 size, RenderTargetFormat format, unsigned int id, AssetHandle handle);
		Texture(AssetType type, unsigned int width, unsigned int height, RenderTargetFormat format, AssetHandle handle);
		void Attach(unsigned int attachment, unsigned int mip) override;
	public:
		~Texture();

		unsigned int GetID() const { return m_id; }

		glm::uvec2 GetSize() const override { return m_size; }

		RenderTargetFormat GetInternalFormat() const { return m_internalFormat; }

		void SetParameter(unsigned int parameter, unsigned int value);
		void SetParameter(unsigned int parameter, float* value);

		void Bind(unsigned int slot);
		void Bind();
	};

	//TEXTURE 2D ---------------------------------------------------------------------------

	class Texture2D : public Texture {
	public:
		Texture2D(unsigned int width, unsigned int height, RenderTargetFormat format, unsigned int mips = 1, AssetHandle handle = INVALID_ASSET);
		
		Texture2D(Texture2D&& other) noexcept;
		Texture2D& operator=(Texture2D&& other) noexcept;
		
		void UploadData(ImageFormat format, PixelDataType, void* data);
	};

	//TEXTURE 2D ARRAY ----------------------------------------------------------------------

	class Texture2DArray : public Texture {
	private:
		unsigned int m_layers = 0;
	public:
		Texture2DArray(unsigned int width, unsigned int height, unsigned int depth, RenderTargetFormat format, unsigned int mips = 1, AssetHandle handle = INVALID_ASSET);

		Texture2DArray(Texture2DArray&& other) noexcept;
		Texture2DArray& operator=(Texture2DArray&& other) noexcept;

		unsigned int GetLayers() const { return m_layers; }

		void UploadData(ImageFormat format, PixelDataType pixelDataType, void* data);
		void UploadDataLayer(unsigned int layer, ImageFormat format, PixelDataType pixelDataType, void* data);
	};

	//TEXTURE 3D ---------------------------------------------------------------------------

	class Texture3D : public Texture {
	private:
		unsigned int m_depth = 0;
	public:
		Texture3D(unsigned int width, unsigned int height, unsigned int depth, RenderTargetFormat format, unsigned int mips = 1, AssetHandle handle = INVALID_ASSET);

		Texture3D(Texture3D&& other) noexcept;
		Texture3D& operator=(Texture3D&& other) noexcept;

		unsigned int GetDepth() const { return m_depth; }

		void UploadData(ImageFormat format, PixelDataType pixelDataType, void* data);
	};

	//TEXTURE CUBE MAP ---------------------------------------------------------------------

	class TextureCubemap : public Texture {
	public:
		TextureCubemap(unsigned int resolution, RenderTargetFormat format, unsigned int mips = 1, AssetHandle handle = INVALID_ASSET);

		TextureCubemap(TextureCubemap&& other) noexcept;
		TextureCubemap& operator=(TextureCubemap&& other) noexcept;

		void UploadFaceData(unsigned int face, ImageFormat format, PixelDataType pixelDataType, void* data);
	};

	//TEXTURE CUBE MAP ARRAY ----------------------------------------------------------------

	class TextureCubemapArray : public Texture {
	private:
		unsigned int m_layers = 0;
	public:
		TextureCubemapArray(unsigned int resolution, unsigned int layers, RenderTargetFormat format, unsigned int mips = 1, AssetHandle handle = INVALID_ASSET);

		TextureCubemapArray(TextureCubemapArray&& other) noexcept;
		TextureCubemapArray& operator=(TextureCubemapArray&& other) noexcept;

		unsigned int GetLayers() const { return m_layers; }
	};

	template<>
	struct Shader::UniformSetter<Ref<Texture>> {
		static void Set(Shader& shader, const std::string& uniformID, const Ref<Texture>& value) {
			int slot = shader.GetUniformInt(uniformID);
			THROW_IF(slot < 0);

			value->Bind(slot);
		}
	};

	template<>
	struct Shader::UniformSetter<Ref<Texture2D>> {
		static void Set(Shader& shader, const std::string& uniformID, const Ref<Texture2D>& value) {
			shader.SetUniform<Ref<Texture>>(uniformID, value);
		}
	};

	template<>
	struct Shader::UniformSetter<Ref<Texture2DArray>> {
		static void Set(Shader& shader, const std::string& uniformID, const Ref<Texture2DArray>& value) {
			shader.SetUniform<Ref<Texture>>(uniformID, value);
		}
	};

	template<>
	struct Shader::UniformSetter<Ref<Texture3D>> {
		static void Set(Shader& shader, const std::string& uniformID, const Ref<Texture3D>& value) {
			shader.SetUniform<Ref<Texture>>(uniformID, value);
		}
	};

	template<>
	struct Shader::UniformSetter<Ref<TextureCubemap>> {
		static void Set(Shader& shader, const std::string& uniformID, const Ref<TextureCubemap>& value) {
			shader.SetUniform<Ref<Texture>>(uniformID, value);
		}
	};

	template<>
	struct Shader::UniformSetter<Ref<TextureCubemapArray>> {
		static void Set(Shader& shader, const std::string& uniformID, const Ref<TextureCubemapArray>& value) {
			shader.SetUniform<Ref<Texture>>(uniformID, value);
		}
	};
}