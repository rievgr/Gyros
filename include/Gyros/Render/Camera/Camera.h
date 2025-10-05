//Abstract camera class. Cameras aren't necesserily tied to window, however they should provide event handlers to make using them with one easier. The base class only handles the resize event
//to adjust it's aspect ratio. UpdateCamera should be called every frame, base implementation does nothing.

#pragma once

#include "Gyros/Window/Window.h"
#include <glm/glm.hpp>

namespace Gyros {

	class Camera : public EventHandler {
	public:
		float aspectRatio;
		float verticalFov;
		float nearPlane;
		float farPlane;

		Camera(float aspectRatio, float verticalFov, float nearPlane, float farPlane) 
			: aspectRatio(aspectRatio), verticalFov(verticalFov), nearPlane(nearPlane), farPlane(farPlane) {}

		virtual glm::vec3 GetPosition() const = 0;
		virtual glm::mat3 GetOrientation() const = 0;

		virtual glm::mat4 GetView() const;
		virtual glm::mat4 GetProjection() const;

		virtual bool HandleEvent(Event& event) override;
		virtual void UpdateCamera(const Window& window) {}
	};
}