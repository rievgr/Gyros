#pragma once

#define GLM_ENABLE_EXPERIMENTAL

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <glm/gtx/euler_angles.hpp>

namespace Gyros {

	class Transformation {
	public:
		glm::vec3 position = glm::vec3(0);
		glm::vec3 scale = glm::vec3(1);
		glm::mat3 orientation = glm::mat3(1);

		Transformation() = default;
		Transformation(const glm::vec3& position, const glm::vec3& scale, const glm::mat3& orientation) : position(position), scale(scale), orientation(orientation) {}
	
		Transformation(const Transformation& other) = default;
		Transformation& operator=(const Transformation& other) = default;

		Transformation(const glm::mat4 transformation) {
			position = glm::vec3(transformation[3]);

			scale[0] = glm::length(glm::vec3(transformation[0]));
			scale[1] = glm::length(glm::vec3(transformation[1]));
			scale[2] = glm::length(glm::vec3(transformation[2]));

			orientation[0] = glm::normalize(glm::vec3(transformation[0]));
			orientation[1] = glm::normalize(glm::vec3(transformation[1]));
			orientation[2] = glm::normalize(glm::vec3(transformation[2]));
		}

		Transformation& operator=(const glm::mat4 transformation) {
			position = glm::vec3(transformation[3]);

			scale[0] = glm::length(glm::vec3(transformation[0]));
			scale[1] = glm::length(glm::vec3(transformation[1]));
			scale[2] = glm::length(glm::vec3(transformation[2]));

			orientation[0] = glm::normalize(glm::vec3(transformation[0]));
			orientation[1] = glm::normalize(glm::vec3(transformation[1]));
			orientation[2] = glm::normalize(glm::vec3(transformation[2]));
			return *this;
		}

		Transformation& SetPosition(const glm::vec3& position) {
			this->position = position;
			return *this;
		}

		Transformation& SetPosition(float x, float y, float z) {
			return SetPosition(glm::vec3(x, y, z));
		}
		
		Transformation& SetScale(const glm::vec3& scale) {
			this->scale = scale;
			return *this;
		}

		Transformation& SetScale(float scaleX, float scaleY, float scaleZ) {
			return SetScale(glm::vec3(scaleX, scaleY, scaleZ));
		}

		Transformation& SetScale(float scale) {
			return SetScale(glm::vec3(scale, scale, scale));
		}

		Transformation& SetOrientation(const glm::mat3& orientation) {
			this->orientation = orientation;
			return *this;
		}

		Transformation& SetOrientation(const glm::vec3& orientation) {
			return SetOrientation(glm::eulerAngleXYZ(orientation.x, orientation.y, orientation.z));
		}

		operator glm::mat4() const {
			return glm::translate(glm::mat4(1.0f), position) * glm::mat4(orientation) * glm::scale(glm::mat4(1.0f), scale);
		}

		Transformation operator*(const Transformation& other) const {
			return Transformation(position + other.position, scale * other.scale, orientation * other.orientation);
		}

		static Transformation CombineWithParent(const Transformation& parent, const Transformation& transform) {
			return Transformation(
				parent.scale * (parent.orientation * transform.position) + parent.position,
				parent.scale * transform.scale,
				parent.orientation * transform.orientation);
		}

		static Transformation StripParent(const Transformation& combined, const Transformation& parent) {
			//result.position = parent.scale * (parent.orientation * transform.position) + parent.position
			//transpose(parent.orientation) * ((result.position - parent.position) / parent.scale) = transform.position

			//result.scale = parent.scale *transform.scale => transform.scale = 
			//result.orientation = parent.orie * transform.orie => transform.orie = transpose(parent.orie) * result.orie
			
			return Transformation(
				glm::transpose(parent.orientation) * ((combined.position - parent.position) / parent.scale),
				combined.scale / parent.scale,
				glm::transpose(parent.orientation) * combined.orientation);
		}
	};
}