#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>

#include "GameObject.hpp"
#include "Components/Base/Component.hpp"
#include "Components/System/Transform.hpp"
#include "Components/Base/Behaviour.hpp"

#include "Vector3.hpp"
#include "Vector4.hpp"
#include "Matrix4x4.hpp"

namespace VoidCore
{
	class Camera : public Behaviour
	{
	private:
		float aspectRatio = 16.0f / 9.0f;
		Vector4 planes[6];
		Matrix4x4 cameraMatrix = glm::mat4(1.0f);
		Matrix4x4 projection = glm::mat4(1.0f);
		Matrix4x4 orthoProjection = glm::mat4(1.0f);
		Matrix4x4 view = glm::mat4(1.0f);

	public:
		float fov = 75;
		float neardist = 0.01f;
		float fardist = 1000;

		void Update() override;

		Matrix4x4 GetViewMatrix() const;
		Matrix4x4 GetProjectionMatrix() const;
		Matrix4x4 GetOrthoProjection() const;
		bool IsPointInFrustum(const Vector3 &point, float radius = 0.0f);
	};
}