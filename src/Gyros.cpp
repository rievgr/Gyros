#include "Gyros/Gyros.h"
#include "Gyros/Render/Shader/ShaderLoader.h"
#include "Gyros/Render/Model/GeometryLoader.h"

#include "Gyros/Render/Texture/TextureLoader.h"
#include "Gyros/Render/Environment/EnvironmentLoader.h"
#include "Gyros/Render/Pipeline/SkyboxPass.h"
#include "Gyros/Render/Pipeline/LDRConversionPass.h"
#include "Gyros/Render/Pipeline/LightingPass.h"
#include "Gyros/Render/Pipeline/ScreenGeometryPass.h"
#include "Gyros/Render/Pipeline/CascadedSMPass.h"
#include "Gyros/Render/Pipeline/PointSMPass.h"
#include "Gyros/Render/Pipeline/PixelPickingPass.h"

#include <glad/glad.h>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_glfw.h>

namespace Gyros {

	Ref<AssetManager> assetManager;
	Ref<AssetSerializers> assetSerializers;
	Ref<ComponentSerializers> componentSerializers;
	Ref<Window> window;

	AssetHandle EQUIRECTANGULAR_TO_CUBEMAP_SHADER_HANDLE;
	AssetHandle SKYBOX_SHADER_HANDLE;
	AssetHandle LDR_CONVERSION_SHADER_HANDLE;

	AssetHandle CONVOLUTION_SHADER_HANDLE;
	AssetHandle CASCADED_SM_SHADER_HANDLE;
	AssetHandle POINT_SM_SHADER_HANDLE;
	AssetHandle PREFILTER_CONVOLUTION_SHADER_HANDLE;
	AssetHandle PBR_SHADER_HANDLE;
	AssetHandle SIMPLE_SHADER_HANDLE;
	AssetHandle GEOMETRY_STAGE_SHADER_HANDLE;
	AssetHandle VIEW_GEOMETRY_STAGE_SHADER_HANDLE;
	AssetHandle ENVIRONMENT_REFLECTION_SHADER_HANDLE;

	AssetHandle BRDF_MAP_HANDLE;

	AssetHandle XY_PLANE_MODEL_HANDLE;
	AssetHandle CUBE_MODEL_HANDLE;

	AssetHandle PIXEL_PICKING_SHADER_HANDLE;

	void Initialize(unsigned int windowWidth, unsigned int windowHeight, const std::string& windowTitle) {
		int glfwSuccess = glfwInit();
		THROW_IFN(glfwSuccess);

#ifdef _DEBUG
		glfwSetErrorCallback([](int errorCode, const char* description) { GS_ASSERT_MESSAGE(false, "GLFW error {}: {}", errorCode, description); });
		glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, true);
#endif
		
		window = MakeRef<Window>(windowWidth, windowHeight, windowTitle);

		int gladSuccess = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
		THROW_IFN(gladSuccess);

		glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
		//glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

#ifdef _DEBUG
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
		glDebugMessageCallback([](GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length, const GLchar* msg, const void* data) {
			if (type == GL_DEBUG_TYPE_ERROR || type == GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR) {
				GS_ASSERT_MESSAGE(false, "[GL | {}] {}\n{}", (type == GL_DEBUG_TYPE_ERROR ? "ERROR" : "UNDEFINED BEHAVIOUR"), msg, std::stacktrace::current(5));
			}
			}, nullptr);
#endif
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGui::StyleColorsDark();
		ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
#if 0
	
		
		ImGui::GetIO().FontGlobalScale = 1.2f;
		ImGui::GetStyle().ScrollbarRounding = 0.0f;
		ImGui::GetStyle().ScrollbarSize = 20.0f;
		ImGui::GetStyle().WindowPadding = ImVec2(5,5);
		ImGui::GetStyle().FramePadding = ImVec2(2, 2);
		ImGui::GetStyle().Colors[ImGuiCol_WindowBg] = ImVec4(0, 0, 0, 1);
		ImGui::GetStyle().Colors[ImGuiCol_TitleBg] = ImVec4(0.1, 0.1, 0.1, 1);
		ImGui::GetStyle().Colors[ImGuiCol_TitleBgActive] = ImVec4(0.2, 0.2, 0.2, 1);
		ImGui::GetStyle().Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.1, 0.1, 0.1, 1);
		ImGui::GetStyle().Colors[ImGuiCol_DockingPreview] = ImVec4(0.1, 0.1, 0.1, 1);
		ImGui::GetStyle().Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.1, 0.1, 0.1, 1);
		ImGui::GetStyle().Colors[ImGuiCol_Header] = ImVec4(0.2, 0.2, 0.2, 1);
		ImGui::GetStyle().Colors[ImGuiCol_HeaderActive] = ImVec4(0.3, 0.3, 0.3, 1);
		ImGui::GetStyle().Colors[ImGuiCol_HeaderHovered] = ImVec4(0.3, 0.3, 0.3, 1);

		ImGui::GetStyle().Colors[ImGuiCol_Tab] = ImVec4(0.2, 0.2, 0.2, 1);
		ImGui::GetStyle().Colors[ImGuiCol_TabHovered] = ImVec4(0.4, 0.4, 0.4, 1);
		ImGui::GetStyle().Colors[ImGuiCol_TabSelected] = ImVec4(0.4, 0.4, 0.4, 1);
		ImGui::GetStyle().Colors[ImGuiCol_TabActive] = ImVec4(0.4, 0.4, 0.4, 1);
		ImGui::GetStyle().Colors[ImGuiCol_TabDimmed] = ImVec4(0.2, 0.2, 0.2, 1);
		ImGui::GetStyle().Colors[ImGuiCol_TabDimmedSelected] = ImVec4(0.4, 0.4, 0.4, 1);
		ImGui::GetStyle().Colors[ImGuiCol_TabDimmedSelectedOverline] = ImVec4(0.4, 0.4, 0.4, 1);
		ImGui::GetStyle().Colors[ImGuiCol_TabSelectedOverline] = ImVec4(0.4, 0.4, 0.4, 1);

		ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(0.2, 0.2, 0.2, 1);
		ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.3, 0.3, 0.3, 1);
		ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(0.2, 0.2, 0.2, 1);

		ImGui::GetStyle().Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.2, 0.2, 0.2, 1);
		ImGui::GetStyle().Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.2, 0.2, 0.2, 1);
		ImGui::GetStyle().Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.4, 0.4, 0.4, 1);

		ImGui::GetStyle().Colors[ImGuiCol_CheckMark] = ImVec4(1, 1, 1, 1);
		ImGui::GetStyle().Colors[ImGuiCol_SliderGrabActive] = ImVec4(1, 1, 1, 1);
		ImGui::GetStyle().Colors[ImGuiCol_SliderGrab] = ImVec4(0.8, 0.8, 0.8, 0.8);

		ImGui::GetStyle().Colors[ImGuiCol_ResizeGrip] = ImVec4(0, 0, 0, 0);
		ImGui::GetStyle().Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.2, 0.2, 0.2, 1);
		ImGui::GetStyle().Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.4, 0.4, 0.4, 1);

		ImGui::GetStyle().Colors[ImGuiCol_Separator] = ImVec4(0, 0, 0, 0);
		ImGui::GetStyle().Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.2, 0.2, 0.2, 1);
		ImGui::GetStyle().Colors[ImGuiCol_SeparatorActive] = ImVec4(0.4, 0.4, 0.4, 1);

		ImGui::GetStyle().Colors[ImGuiCol_Button] = ImVec4(0.4, 0.4, 0.4, 0.6);
		ImGui::GetStyle().Colors[ImGuiCol_ButtonHovered] = ImVec4(0.4, 0.4, 0.4, 0.8);
		ImGui::GetStyle().Colors[ImGuiCol_ButtonActive] = ImVec4(0.4, 0.4, 0.4, 1);
#endif

		ImGui_ImplGlfw_InitForOpenGL(glfwGetCurrentContext(), true);
		ImGui_ImplOpenGL3_Init("#version 430");

		assetManager = MakeRef<AssetManager>();
		assetSerializers = MakeRef<AssetSerializers>();
		componentSerializers = MakeRef<ComponentSerializers>();

		glLineWidth(3);
	}

	void LoadRequiredAssets() {
		try {
			EQUIRECTANGULAR_TO_CUBEMAP_SHADER_HANDLE = GetAssetManager()->LoadNamed<Shader>("Equirectangular to cubemap converter",
				std::filesystem::path("resources\\shaders\\equirectangular_to_cubemap.vert"),
				std::filesystem::path("resources\\shaders\\equirectangular_to_cubemap.geom"),
				std::filesystem::path("resources\\shaders\\equirectangular_to_cubemap.frag")
			)->GetAssetHandle();

			CASCADED_SM_SHADER_HANDLE = GetAssetManager()->LoadNamed<Shader>("Cascaded shadow mapping",
				std::filesystem::path("resources\\shaders\\shadow\\cascaded_sm.vert"),
				std::filesystem::path("resources\\shaders\\shadow\\cascaded_sm.geom"),
				std::filesystem::path("resources\\shaders\\shadow\\cascaded_sm.frag"),
				std::vector<ShaderDefinition>{{"SHADOW_CASCADES", std::to_string(SHADOW_CASCADES)}}
			)->GetAssetHandle();

			POINT_SM_SHADER_HANDLE = GetAssetManager()->LoadNamed<Shader>("Point shadow mapping",
				std::filesystem::path("resources\\shaders\\shadow\\point_sm.vert"),
				std::filesystem::path("resources\\shaders\\shadow\\point_sm.geom"),
				std::filesystem::path("resources\\shaders\\shadow\\point_sm.frag")
			)->GetAssetHandle();

			SKYBOX_SHADER_HANDLE = GetAssetManager()->LoadNamed<Shader>("Skybox",
				std::filesystem::path("resources\\shaders\\skybox.vert"),
				std::filesystem::path("resources\\shaders\\skybox.frag")
			)->GetAssetHandle();

			LDR_CONVERSION_SHADER_HANDLE = GetAssetManager()->LoadNamed<Shader>("LDR conversion",
				std::filesystem::path("resources\\shaders\\ldrconversion.vert"),
				std::filesystem::path("resources\\shaders\\ldrconversion.frag")
			)->GetAssetHandle();

			CONVOLUTION_SHADER_HANDLE = GetAssetManager()->LoadNamed<Shader>("Convolution",
				std::filesystem::path("resources\\shaders\\pbr\\convolution.vert"),
				std::filesystem::path("resources\\shaders\\pbr\\convolution.geom"),
				std::filesystem::path("resources\\shaders\\pbr\\convolution.frag")
			)->GetAssetHandle();

			PREFILTER_CONVOLUTION_SHADER_HANDLE = GetAssetManager()->LoadNamed<Shader>("Prefilter convolution",
				std::filesystem::path("resources\\shaders\\pbr\\prefilter_convolution.vert"),
				std::filesystem::path("resources\\shaders\\pbr\\prefilter_convolution.geom"),
				std::filesystem::path("resources\\shaders\\pbr\\prefilter_convolution.frag")
			)->GetAssetHandle();

			PBR_SHADER_HANDLE = GetAssetManager()->LoadNamed<Shader>("PBR Shader",
				std::filesystem::path("resources\\shaders\\pbr\\pbr.vert"),
				std::filesystem::path("resources\\shaders\\pbr\\pbr.frag"),
				std::vector<ShaderDefinition>{
					{ "SHADOW_CASCADES", std::to_string(SHADOW_CASCADES)},
					{ "MAX_DIRECTIONAL_LIGHTS", std::to_string(MAX_DIRECTIONAL_LIGHTS) },
					{ "MAX_CASCADED_SHADOW_LIGHTS", std::to_string(MAX_CASCADE_SHADOW_LIGHTS) },
					{ "MAX_POINT_LIGHTS", std::to_string(MAX_POINT_LIGHTS) },
					{ "MAX_POINT_SHADOW_LIGHTS", std::to_string(MAX_POINT_SHADOW_LIGHTS) },
					{ "MAX_SPOT_LIGHTS", std::to_string(MAX_SPOT_LIGHTS) }, }
			)->GetAssetHandle();

			PIXEL_PICKING_SHADER_HANDLE = GetAssetManager()->LoadNamed<Shader>("Pixel Picking",
				std::filesystem::path("resources\\shaders\\pixel_pick.vert"),
				std::filesystem::path("resources\\shaders\\pixel_pick.frag")
			)->GetAssetHandle();

			SIMPLE_SHADER_HANDLE = GetAssetManager()->LoadNamed<Shader>("Simple Shader",
				std::filesystem::path("resources\\shaders\\simple.vert"),
				std::filesystem::path("resources\\shaders\\simple.frag")
			)->GetAssetHandle();

			BRDF_MAP_HANDLE = GetAssetManager()->LoadNamed<Texture2D>("BRDF Integration Map",std::filesystem::path("resources\\brdf.png"), RenderTargetFormat::RG_32F)->GetAssetHandle();
			//GetAssetManager().Get<Texture2D>(BRDF_MAP_HANDLE)->SetParameter(GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
			//GetAssetManager().Get<Texture2D>(BRDF_MAP_HANDLE)->SetParameter(GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

			XY_PLANE_MODEL_HANDLE = GetAssetManager()->LoadNamed<Geometry>("XY Plane", std::filesystem::path("resources\\models\\plane\\xy_plane.obj"), true)->GetAssetHandle();
			CUBE_MODEL_HANDLE = GetAssetManager()->LoadNamed<Geometry>("Cube", std::filesystem::path("resources\\models\\cube.obj"), true)->GetAssetHandle();

			AssetLoader<TextureCubemap>::equirectangularToCubemapConverter = GetAssetManager()->Get<Shader>(EQUIRECTANGULAR_TO_CUBEMAP_SHADER_HANDLE);
			AssetLoader<TextureCubemap>::xyPlaneGeometry = GetAssetManager()->Get<Geometry>(XY_PLANE_MODEL_HANDLE)->vertexContainers[0];
			AssetLoader<Environment>::convolutionShader = GetAssetManager()->Get<Shader>(CONVOLUTION_SHADER_HANDLE);
			AssetLoader<Environment>::prefilterConvolutionShader = GetAssetManager()->Get<Shader>(PREFILTER_CONVOLUTION_SHADER_HANDLE);
			AssetLoader<Environment>::xyPlaneGeometry = GetAssetManager()->Get<Geometry>(XY_PLANE_MODEL_HANDLE)->vertexContainers[0];
		} catch (const std::runtime_error& error) {
			GS_ASSERT_MESSAGE(false, "{}", error.what());
		}

		SkyboxPass::skyboxShader = GetAssetManager()->Get<Shader>(SKYBOX_SHADER_HANDLE);
		SkyboxPass::cubeGeometry = GetAssetManager()->Get<Geometry>(CUBE_MODEL_HANDLE)->vertexContainers[0];
		LDRConversionPass::conversionShader = GetAssetManager()->Get<Shader>(LDR_CONVERSION_SHADER_HANDLE);
		LDRConversionPass::xyPlaneGeometry = GetAssetManager()->Get<Geometry>(XY_PLANE_MODEL_HANDLE)->vertexContainers[0];
		LightingPass::simpleShader = GetAssetManager()->Get<Shader>(SIMPLE_SHADER_HANDLE);
		LightingPass::pbrShader = GetAssetManager()->Get<Shader>(PBR_SHADER_HANDLE);
		LightingPass::brdfIntegrationMap = GetAssetManager()->Get<Texture2D>(BRDF_MAP_HANDLE);
		LightingPass::jitteredPCFFilter = GenerateJitteredPCFFilter(16, 8);
		
		CascadedSMPass::shadowMappingShader = GetAssetManager()->Get<Shader>(CASCADED_SM_SHADER_HANDLE);
		PointSMPass::shadowMappingShader = GetAssetManager()->Get<Shader>(POINT_SM_SHADER_HANDLE);

		PixelPickingPass::pixelPickingShader = GetAssetManager()->Get<Shader>(PIXEL_PICKING_SHADER_HANDLE);
	}

	Ref<AssetManager> GetAssetManager() {
		return assetManager;
	}

	Ref<AssetSerializers> GetAssetSerializers() {
		return assetSerializers;
	}

	Ref<ComponentSerializers> GetComponentSerializers() {
		return componentSerializers;
	}

	Ref<Window> GetWindow() {
		return window;
	}

	Ref<RenderingPipeline> MakeDevPipeline(Ref<Environment> environment, Ref<FrameBuffer> pipelineOutput) {
		Ref<RenderingPipeline> pipeline = MakeRef<RenderingPipeline>();

		IntermediaryFrameBuffers framebuffers;
		framebuffers.lastUsed = 0;
		for (int i = 0; i < 2; i++) {
			framebuffers.framebuffers[i] = MakeRef<FrameBuffer>();
			framebuffers.framebuffers[i]->Bind();
			framebuffers.framebuffers[i]->AddAttachment(FBAttachment::COLOR_0, MakeRef<Texture2D>(pipelineOutput->GetPrefferedViewport().x, pipelineOutput->GetPrefferedViewport().y, RenderTargetFormat::RGBA_32F));
			framebuffers.framebuffers[i]->AddAttachment(FBAttachment::DEPTH, MakeRef<Texture2D>(pipelineOutput->GetPrefferedViewport().x, pipelineOutput->GetPrefferedViewport().y, RenderTargetFormat::DEPTH_32F));
		}

		pipeline->GetPipelineData()->Set(INTERMEDIARY_FRAMEBUFFERS, framebuffers);
		pipeline->GetPipelineData()->Set(OUTPUT_FRAMEBUFFER, pipelineOutput);

		std::unique_ptr<SkyboxPass> skyboxPass = std::make_unique<SkyboxPass>();
		pipeline->GetPipelineData()->Set(SKYBOX, environment->skybox);

		std::unique_ptr<LightingPass> lightingPass = std::make_unique<LightingPass>();
		pipeline->GetPipelineData()->Set(IRRADIANCE_MAP, environment->irradianceMap);
		pipeline->GetPipelineData()->Set(PREFILTERED_ENVIRONMENT_MAP, environment->prefilteredEnvironmentMap);

		std::unique_ptr<LDRConversionPass> ldrConversionPass = std::make_unique<LDRConversionPass>();
		ldrConversionPass->IsLastPass = true;

		pipeline->PushPassBack(std::make_unique<CascadedSMPass>());
		pipeline->PushPassBack(std::make_unique<PointSMPass>());
		pipeline->PushPassBack(std::move(skyboxPass));
		pipeline->PushPassBack(std::move(lightingPass));
		pipeline->PushPassBack(std::move(ldrConversionPass));
		pipeline->PushPassBack(MakeUniqueRef<PixelPickingPass>());

		return pipeline;
	}
}