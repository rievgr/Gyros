#define STB_IMAGE_IMPLEMENTATION

#include "Gyros/Render/Texture/TextureLoader.h"
#include "Gyros/Render/Model/Geometry.h"
#include "Gyros/common.h"
#include "stb_image.h"

namespace Gyros {

	Ref<Asset> AssetLoader<Texture2D>::Load(AssetHandle handle, AssetManager& assetManager, Ref<Asset> memory) {
		int width, height;
		ImageFormat imageformat;
		PixelDataType pixelDataType;
		void* data;

		int channels;
		float* floatData = stbi_loadf(m_filePath.string().c_str(), &width, &height, &channels, 0);
		void* byteData = stbi_load(m_filePath.string().c_str(), &width, &height, &channels, 0);

		THROW_IF_MESSAGE(floatData == nullptr && byteData == nullptr, "Unable to process file {}", m_filePath.string().c_str());

		switch (channels) {
		case 4: imageformat = ImageFormat::RGBA; break;
		case 3: imageformat = ImageFormat::RGB; break;
		case 2: imageformat = ImageFormat::RG; break;
		case 1: imageformat = ImageFormat::R; break;
		default: THROW("Unexpected channel amount: {}", channels);
		};

		if (floatData != nullptr) {
			pixelDataType = PixelDataType::FLOAT;
			data = floatData;
		} else {
			pixelDataType = PixelDataType::UNSIGNED_BYTE;
			data = byteData;
		}

		THROW_IF(data == nullptr);
		Ref<Texture2D> texture = MakeRef<Texture2D>(width, height, m_textureFormat, 1, handle);
		texture->Bind();
		texture->UploadData(imageformat, pixelDataType, data);

		stbi_image_free(data);
		if (memory == nullptr)
			return texture;

		Ref<Texture2D> previous = CastRef<Texture2D>(memory);
		*previous.get() = std::move(*texture.get());

		return previous;
	}

	Ref<Shader> AssetLoader<TextureCubemap>::equirectangularToCubemapConverter;
	Ref<VertexContainer> AssetLoader<TextureCubemap>::xyPlaneGeometry;
	Ref<FrameBuffer> AssetLoader<TextureCubemap>::s_converterFB;

	void AssetLoader<TextureCubemap>::ConvertEquirectangularToCubemap(Ref<Texture2D> equirectangular, Ref<TextureCubemap> cubemap) {
		THROW_IF(equirectangularToCubemapConverter == nullptr);		
		s_converterFB->Bind();
		s_converterFB->AddAttachment(FBAttachment::COLOR_0, cubemap);
		s_converterFB->UpdateState();

		GS_ASSERT(s_converterFB->IsComplete());

		equirectangularToCubemapConverter->Use();
		equirectangularToCubemapConverter->SetUniformArray("faceTransformations", CUBEMAP_FACE_TRANSFORMATIONS);
		
		equirectangular->Bind(0);
		xyPlaneGeometry->Draw();
	}

	Ref<Asset> AssetLoader<TextureCubemap>::Load(AssetHandle handle, AssetManager& assetManager, Ref<Asset> memory) {
		Ref<Texture2D> equirectangular = CastRef<Texture2D>(AssetLoader<Texture2D>(m_filePath, m_textureFormat).Load(INVALID_ASSET, assetManager));
		Ref<TextureCubemap> cubemap = MakeRef<TextureCubemap>(equirectangular->GetSize().y, equirectangular->GetInternalFormat(), 1, handle);
		ConvertEquirectangularToCubemap(equirectangular, cubemap);

		if (memory == nullptr)
			return cubemap;

		Ref<TextureCubemap> previous = CastRef<TextureCubemap>(memory);
		*previous.get() = std::move(*cubemap.get());

		return memory;
	}
}