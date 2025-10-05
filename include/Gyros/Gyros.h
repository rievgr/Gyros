#pragma once

#include "Gyros/Window/Window.h"
#include "Gyros/Asset/Asset.h"
#include "Gyros/Asset/AssetSerializer.h"
#include "Gyros/Entity/EntitySerializer.h"

#include "Gyros/Render/Pipeline/Pipeline.h"
#include "Gyros/Render/Environment/Environment.h"

namespace Gyros {

	extern AssetHandle EQUIRECTANGULAR_TO_CUBEMAP_SHADER_HANDLE;
	extern AssetHandle SKYBOX_SHADER_HANDLE;
	extern AssetHandle LDR_CONVERSION_SHADER_HANDLE;

	extern AssetHandle CONVOLUTION_SHADER_HANDLE;
	extern AssetHandle CASCADED_SM_SHADER_HANDLE;
	extern AssetHandle POINT_SM_SHADER_HANDLE;
	extern AssetHandle PREFILTER_CONVOLUTION_SHADER_HANDLE;
	extern AssetHandle PBR_SHADER_HANDLE;
	extern AssetHandle SIMPLE_SHADER_HANDLE;
	extern AssetHandle GEOMETRY_STAGE_SHADER_HANDLE;
	extern AssetHandle VIEW_GEOMETRY_STAGE_SHADER_HANDLE;
	extern AssetHandle ENVIRONMENT_REFLECTION_SHADER_HANDLE;

	extern AssetHandle BRDF_MAP_HANDLE;

	extern AssetHandle XY_PLANE_MODEL_HANDLE;
	extern AssetHandle CUBE_MODEL_HANDLE;

	extern AssetHandle PIXEL_PICKING_SHADER_HANDLE;

	void Initialize(unsigned int windowWidth, unsigned int windowHeight, const std::string& windowTitle = "Gyros");
	void LoadRequiredAssets();

	Ref<AssetManager> GetAssetManager();
	Ref<AssetSerializers> GetAssetSerializers();
	Ref<ComponentSerializers> GetComponentSerializers();
	Ref<Window> GetWindow();

	Ref<RenderingPipeline> MakeDevPipeline(Ref<Environment> environment, Ref<FrameBuffer> pipelineOutput = FrameBuffer::GetDefault());
}