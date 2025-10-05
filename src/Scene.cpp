#include "Gyros/Scene/Scene.h"
#include "Gyros/FileUtil.h"
#include "Gyros/Gyros.h"

namespace Gyros {

	void SerializeScene(const Scene& scene, const std::filesystem::path& outputFile) {
		json::jobject output;
		output["name"] = scene.GetSceneName();
		output["gyros_version"] = "v1.0";

		json::jobject assetSection;
		json::jobject entitySection;

		AssetManagerSerializer instance(scene.GetAssetManager(), Gyros::GetAssetSerializers(), assetSection);
		instance.Serialize();

		SerializeECS(*scene.GetECS(), *Gyros::GetComponentSerializers(), *scene.GetAssetManager(), entitySection);

		output["assets"] = instance.GetJSON();
		output["entities"] = entitySection;

		if (scene.environment == nullptr)
			return;

		if (scene.environment->GetAssetHandle() == INVALID_ASSET) {
			GS_ASSERT_MESSAGE(false, "Haven't implemented non asset environment serializing");
			return;
		}

		output["environment"] = std::to_string(scene.environment->GetAssetHandle());
		WriteFile(outputFile, output.pretty());
	}

	void DeserializeScene(Scene& scene, const std::filesystem::path& inputFile) {
		std::string rawInput = ReadFile(inputFile);
		json::jobject input;
		try {
			input = json::jobject::parse(rawInput);
		} catch (const json::parsing_error& error) {
			THROW("Error encountered while parsing json: {}", error.what());
		}
		
		scene.m_sceneName = input["name"].as_string();

		AssetManagerSerializer instane(scene.GetAssetManager(), Gyros::GetAssetSerializers(), input["assets"].as_object());
		instane.Deserialize();

		DeserializeECS(*scene.GetECS(), *Gyros::GetComponentSerializers(), *scene.GetAssetManager(), input["entities"].as_object());
		if (input.has_key("environment"))
			scene.environment = scene.GetAssetManager()->Get<Environment>(stoull(input["environment"].as_string()));
	}

}