#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>

#include "GameObject.hpp"
#include "Components/Base/Component.hpp"
#include "Components/System/Transform.hpp"
#include "Components/Base/Behaviour.hpp"

namespace VoidCore
{
	class Camera : public Behaviour
	{
	private:
		float aspectRatio = 16.0f / 9.0f;
		glm::vec4 planes[6];
		glm::mat4 cameraMatrix = glm::mat4(1.0f);
		glm::mat4 projection = glm::mat4(1.0f);
		glm::mat4 orthoProjection = glm::mat4(1.0f);
		glm::mat4 view = glm::mat4(1.0f);

	public:
		float fov = 75;
		float neardist = 0.01f;
		float fardist = 1000;

		void Update() override;

		glm::mat4 GetViewMatrix() const;
		glm::mat4 GetProjectionMatrix() const;
		glm::mat4 GetOrthoProjection() const;
		Ref<>
		bool IsPointInFrustum(const glm::vec3 &point, float radius = 0.0f);
	};
}