#include "Gyros/Render/Pipeline/SkyboxPass.h"
#include "Gyros/Render/Texture/TextureLoader.h"
#include <glad/glad.h>

namespace Gyros {

	const TypedDataKey<Ref<TextureCubemap>> SKYBOX;

	Ref<Shader> SkyboxPass::skyboxShader;
	Ref<VertexContainer> SkyboxPass::cubeGeometry;

	void SkyboxPass::Run(PipelineData& renderingData, Ref<Camera> camera) {
		Ref<TextureCubemap> skybox = renderingData.Get(SKYBOX);
		if (skyboxShader == nullptr || cubeGeometry == nullptr || skybox == nullptr) {
			GS_WARN("SkyboxPass quitting, some of the required data wasn't provided: (Shader: {}, Cube: {}, Skybox: {})", skyboxShader != nullptr, cubeGeometry != nullptr, skybox != nullptr);
			return;
		}

		skyboxShader->Use();
		skyboxShader->SetUniform("cameraProjection", camera->GetProjection());
		skyboxShader->SetUniform("cameraView", camera->GetView());

		renderingData.Get(INTERMEDIARY_FRAMEBUFFERS).framebuffers[0]->Bind(true);
		renderingData.Get(INTERMEDIARY_FRAMEBUFFERS).lastUsed = 0;

		glDepthMask(GL_FALSE);
		
		skybox->Bind(0);

		cubeGeometry->Draw();

		glDepthMask(GL_TRUE);
	}

}