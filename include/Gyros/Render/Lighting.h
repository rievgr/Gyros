#pragma once

#include "Gyros/Render/Shader/Shader.h"

namespace Gyros {

	struct DirectionalLight {
		glm::vec3 direction;
		glm::vec3 radiance;
		bool castShadow = true;
	};

	struct PointLight {
		glm::vec3 position;
		glm::vec3 radiance;
		bool castShadow = true;
	};

	//not implemented
	struct SpotLight {
		glm::vec3 position;
		glm::vec3 direction;
		glm::vec3 radiance;
		float cuttoffAngle;
		bool castShadow = true;
	};
}