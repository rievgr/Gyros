#define GLM_ENABLE_EXPERIMENTAL

#include "Gyros/Render/Camera/FreeCamera.h"
#include <glm/gtx/euler_angles.hpp>
#include <algorithm>

namespace Gyros {

	glm::mat3 FreeCamera::GetOrientation() const {
		glm::mat3 rotationX = glm::eulerAngleX(rotationEuler.y);
		glm::mat3 rotationY = glm::eulerAngleY(rotationEuler.x);
		return rotationY * rotationX;
	}

	bool FreeCamera::HandleEvent(Event& _event) {
		if (Camera::HandleEvent(_event))
			return true;

		if (_event.GetEventType() == MOUSE_MOVE_EVENT_TYPE) {
			MouseMoveEvent& event = (MouseMoveEvent&)_event;
			if (!event.GetWindow().IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT)) {
				m_lastMousePosition = INVALID_CURSOR_POSITION;
				return false;
			}

			if (m_lastMousePosition == INVALID_CURSOR_POSITION) {
				m_lastMousePosition = event.GetWindow().GetCursorPosition();
				return false;
			}

			glm::vec2 mousePosition = event.GetWindow().GetCursorPosition();
			glm::vec2 delta = mousePosition - m_lastMousePosition;
			m_lastMousePosition = mousePosition;

			rotationEuler -= delta * rotationSensitivity;
			rotationEuler.y = std::clamp(rotationEuler.y, glm::radians(-89.0f), glm::radians(89.0f));
			return true;
		}

		if (_event.GetEventType() == MOUSE_SCROLL_EVENT_TYPE) {
			MouseScrollEvent& event = (MouseScrollEvent&)_event;
			movementSpeed += event.scroll.y * (movementSpeed / 10.0f);
			movementSpeed = std::clamp(movementSpeed, 0.1f, 10000.0f);
			return true;
		}

		return false;
	}

	void FreeCamera::UpdateCamera(const Window& window) {
		float distanceTravelled = movementSpeed * 0.002;
		if (window.IsKeyPressed(GLFW_KEY_W))
			position += GetOrientation() * glm::vec3(0, 0, -distanceTravelled);

		if (window.IsKeyPressed(GLFW_KEY_S))
			position += GetOrientation() * glm::vec3(0, 0, distanceTravelled);

		if (window.IsKeyPressed(GLFW_KEY_A))
			position += GetOrientation() * glm::vec3(-distanceTravelled, 0, 0);

		if (window.IsKeyPressed(GLFW_KEY_D))
			position += GetOrientation() * glm::vec3(distanceTravelled, 0, 0);

		if (window.IsKeyPressed(GLFW_KEY_SPACE))
			position += glm::vec3(0, distanceTravelled, 0);

		if (window.IsKeyPressed(GLFW_KEY_LEFT_SHIFT))
			position += glm::vec3(0, -distanceTravelled, 0);
	}
}