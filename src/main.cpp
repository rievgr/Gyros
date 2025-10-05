#include "Gyros/Gyros.h"

#define GLM_ENABLE_EXPERIMENTAL

#include "Gyros/Render/Environment/EnvironmentLoader.h"
#include "Gyros/Render/Pipeline/SkyboxPass.h"
#include "Gyros/Render/Pipeline/LDRConversionPass.h"
#include "Gyros/Render/Camera/FreeCamera.h"
#include "Gyros/Transformation.h"
#include "Gyros/Render/Pipeline/CascadedSMPass.h"
#include <imgui.h>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/euler_angles.hpp>
#include "Gyros/Entity/ECS.h"
#include "Gyros/Render/RenderLayer.h"
#include <json.h>
#include <fstream>
#include "Gyros/Render/Texture/TextureSerializer.h"
#include "Gyros/Render/Environment/EnvironmentSerializer.h"
#include "Gyros/FileUtil.h"

#include "Gyros/Entity/Component/TransformationComponent.h"
#include "Gyros/Entity/Component/FlagsComponent.h"
#include "Gyros/Entity/Component/ModelComponent.h"

#include "Gyros/Editor/Interface/MaterialInterface.h"

#include "Gyros/Entity/Component/NameComponent.h"
#include "Gyros/Render/Model/Material.h"
#include "Gyros/Editor/EditorLayer.h"

#include "Gyros/Scene/Scene.h"
#include "Gyros/Editor/Interface/TextureInterface.h"
#include "Gyros/Editor/Interface/ModelInterface.h"
#include "Gyros/Editor/Interface/EnvironmentInterface.h"

#include "Gyros/Render/Model/GeometrySerializer.h"

#include "Gyros/Editor/Interface/Component/TransformationInterface.h"
#include "Gyros/Editor/Interface/Component/ModelComponentInterface.h"
#include "Gyros/Render/Model/MaterialSerializer.h"

#include <ImGuizmo.h>

#define LOADING false

using namespace Gyros;

class RenderingLayer : public Layer {
public:
	Ref<RenderingPipeline> pipeline;
	Ref<Camera> camera;

	void OnFrameStart() override {
		pipeline->Reset();
	}

	void OnFrameEnd() override {
		pipeline->Run(camera);
	}
};

//TODO fix the fucking vertical light shadow map breaking (glm::lookAt up axis)
//minimizing window causes crash
//todo no camera movement when typing in imgui text input

int main() {
	try {
		Gyros::Initialize(1920, 1080);
		Gyros::LoadRequiredAssets();

		Gyros::GetAssetSerializers()->RegisterSerializer(AssetType(typeid(Texture2D)), MakeUniqueRef<Texture2DSerializer>());
		Gyros::GetAssetSerializers()->RegisterSerializer(AssetType(typeid(Geometry)), MakeUniqueRef<GeometrySerializer>());
		Gyros::GetAssetSerializers()->RegisterSerializer(AssetType(typeid(Environment)), MakeUniqueRef<EnvironmentSerializer>());
		Gyros::GetAssetSerializers()->RegisterSerializer(AssetType(typeid(Material)), MakeUniqueRef<MaterialSerializer>());

		Gyros::GetComponentSerializers()->RegisterSerializer(ComponentType(typeid(TransformationComponent)), MakeUniqueRef<TransformationComponentSerializer>());
		Gyros::GetComponentSerializers()->RegisterSerializer(ComponentType(typeid(FlagsComponent)), MakeUniqueRef<FlagsComponentSerializer>());
		Gyros::GetComponentSerializers()->RegisterSerializer(ComponentType(typeid(ModelComponent)), MakeUniqueRef<ModelComponentSerializer>());
		Gyros::GetComponentSerializers()->RegisterSerializer(ComponentType(typeid(NameComponent)), MakeUniqueRef<NameComponentSerializer>());

		//Ref<AssetManager> assets = MakeRef<AssetManager>();

		//;
		//AssetHandle cubeHandle = ;
		
		//Ref<ECS> ecs = MakeRef<ECS>();

		Ref<Scene> scene = MakeRef<Scene>("Sandbox");
		scene->environment = scene->GetAssetManager()->Load<Environment>(std::filesystem::path("resources\\environments\\klippad_sunrise_2.hdr"));

		Ref<Geometry> cube = scene->GetAssetManager()->Load<Geometry>(std::filesystem::path("resources\\models\\cube.obj"), true);
	
		Ref<Material> material = MakeRef<Material>(AssetHandle());
		material->SetProperty(PBR_BASE_COLOR, glm::vec3(1, 1, 1));
		material->SetProperty(PBR_METALLIC, 0.5f);
		material->SetProperty(PBR_ROUGHNESS, 0.5f);
		material->SetProperty(PBR_AMBIENT_OCCLUSION, 0.0f);

		scene->GetAssetManager()->Load<Material>(material);

		UUID cubeEntityID;
		for (int i = 0; i < 2; i++) {
			cubeEntityID = UUID();
			scene->GetECS()->AddComponent<TransformationComponent>(cubeEntityID, TransformationComponent{ Transformation().SetPosition(0,i*5,-2).SetScale(10,(i+1)*2,5) });

			ModelComponent component;
			component.geometry = cube;
			component.materials.push_back(std::make_pair(0,material));
			scene->GetECS()->AddComponent<ModelComponent>(cubeEntityID, component);

			scene->GetECS()->AddComponent<FlagsComponent>(cubeEntityID, FlagsComponent{ 0ull });
			scene->GetECS()->AddComponent<NameComponent>(cubeEntityID, NameComponent{ "mycube" + i });
		}

		Ref<Material> lightMaterial = MakeRef<Material>(AssetHandle());
		lightMaterial->SetProperty(PBR_BASE_COLOR, glm::vec3(10, 3, 0));
		lightMaterial->SetProperty(PBR_METALLIC, 0.0f);
		lightMaterial->SetProperty(PBR_ROUGHNESS, 1.0f);
		lightMaterial->SetProperty(PBR_AMBIENT_OCCLUSION, 0.0f);

		ModelComponent component;
		component.geometry = cube;
		component.materials.push_back(std::make_pair(0, lightMaterial));

		UUID lightEntity;
		scene->GetECS()->AddComponent<TransformationComponent>(lightEntity, TransformationComponent{});
		scene->GetECS()->AddComponent<ModelComponent>(lightEntity, component);
		scene->GetECS()->AddComponent<FlagsComponent>(lightEntity, FlagsComponent{NO_CAST_SHADOW_FLAG});

		Ref<RenderingPipeline> pipeline = Gyros::MakeDevPipeline(scene->environment, FrameBuffer::GetDefault());
		pipeline->Reset();

		Ref<Camera> camera = std::make_shared<FreeCamera>((float)Gyros::GetWindow()->GetSize().x / (float)Gyros::GetWindow()->GetSize().y, glm::radians(45.0f), 0.1f, 1000.0f, 20.0f, 0.002f);
		Gyros::GetWindow()->GetEventDispatcher().PushHandlerBack(camera);

		Ref<Texture2D> defaultTexture = MakeRef<Texture2D>(1, 1, RenderTargetFormat::RGBA_8);

		unsigned char color[4] = { 255,0,255,255 };
		defaultTexture->UploadData(ImageFormat::RGBA, PixelDataType::UNSIGNED_BYTE, color);

		UniqueRef<EditorLayer> layer = MakeUniqueRef<EditorLayer>(scene, camera, pipeline);
		layer->RegisterAssetInterface(AssetType(typeid(Texture2D)), MakeUniqueRef<Texture2DInterface>());
		layer->RegisterAssetInterface(AssetType(typeid(Environment)), MakeUniqueRef<EnvironmentInterface>());
		layer->RegisterAssetInterface(AssetType(typeid(Geometry)), MakeUniqueRef<ModelInterface>());
		layer->RegisterAssetInterface(AssetType(typeid(Material)), MakeUniqueRef<MaterialInterface>(defaultTexture));

		layer->RegisterComponentInterface(AssetType(typeid(TransformationComponent)), MakeUniqueRef<TransformationInterface>());
		layer->RegisterComponentInterface(AssetType(typeid(ModelComponent)), MakeUniqueRef<ModelComponentInterface>());

		layer->SelectEntity(cubeEntityID);

		Gyros::GetWindow()->GetLayerStack().PushLayerFront(std::move(layer));

		while (!Gyros::GetWindow()->ShouldClose()) {
			Gyros::GetWindow()->StartFrame();

			PointLight light;
			light.castShadow = true;
			light.position = scene->GetECS()->GetComponent<TransformationComponent>(lightEntity).transformation.position;
			light.radiance = glm::vec3(500,150,0);
			pipeline->GetPipelineData()->Get(POINT_LIGHTS).push_back(light);

			Gyros::GetWindow()->EndFrame();
		}
	} catch (const std::runtime_error& error) {
		GS_ASSERT_MESSAGE(false, "{}", error.what());
	}
}