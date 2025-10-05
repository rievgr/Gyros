#define GLM_ENABLE_EXPERIMENTAL

#include "Gyros/Render/Camera/Camera.h"
#include <glm/gtc/matrix_transform.hpp>

namespace Gyros {

	glm::mat4 Camera::GetView() const {
		return glm::mat4(glm::transpose(GetOrientation())) * glm::translate(glm::mat4(1.0f), -GetPosition());
	}

	glm::mat4 Camera::GetProjection() const {
		return glm::perspective(verticalFov, aspectRatio, nearPlane, farPlane);
	}


	bool Camera::HandleEvent(Event& _event) {
		if (_event.GetEventType() == WINDOW_RESIZE_EVENT_TYPE) {
			WindowResizeEvent& event = (WindowResizeEvent&)_event;
			aspectRatio = (float)event.size.x / (float)event.size.y;
			return true;
		}

		return false;
	}
}