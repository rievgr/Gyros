//Free flying camera, can be moved with WASD and looks around using the mouse, it handles the mouse move and mouse scroll events.

#pragma once

#include "Gyros/Render/Camera/Camera.h"

namespace Gyros {

	class FreeCamera : public Camera {
	private:
		glm::vec2 m_lastMousePosition = INVALID_CURSOR_POSITION;

	public:
		float movementSpeed;
		float rotationSensitivity;

		glm::vec3 position = glm::vec3(0, 0, 0);
		glm::vec2 rotationEuler = glm::vec2(0, 0);

		FreeCamera(float aspectRatio, float verticalFov, float nearPlane, float farPlane, float movementSpeed, float rotationSensitivity)
			: Camera(aspectRatio, verticalFov, nearPlane, farPlane), movementSpeed(movementSpeed), rotationSensitivity(rotationSensitivity) {
		}

		glm::vec3 GetPosition() const override { return position; }
		glm::mat3 GetOrientation() const override;

		bool HandleEvent(Event& event) override;
		void UpdateCamera(const Window& window) override;
	};

}