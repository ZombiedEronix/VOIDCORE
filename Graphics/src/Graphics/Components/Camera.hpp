#pragma once
#pragma once

#include "GameObject.hpp"
#include "Components/System/Transform.hpp"
#include "Components/Base/Behaviour.hpp"

#include "Vector3.hpp"
#include "Vector4.hpp"
#include "Matrix4x4.hpp"
#include "Device/ITexture.hpp"
#include "Device/RHI.hpp"
#include "Graphics/CameraData.hpp"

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

		uint32_t currentWidth = 0;
		uint32_t currentHeight = 0;

		VoidCore::RHI::VRef<VoidCore::RHI::ITexture> gAlbedo;
		VoidCore::RHI::VRef<VoidCore::RHI::ITexture> gNormal;
		VoidCore::RHI::VRef<VoidCore::RHI::ITexture> gDepth;

		void EnsureGBuffer(uint32_t width, uint32_t height);

	public:
		float fov = 75;
		float neardist = 0.01f;
		float fardist = 1000;

		void Update() override;

		Matrix4x4 GetViewMatrix() const;
		Matrix4x4 GetProjectionMatrix() const;
		Matrix4x4 GetOrthoProjection() const;
		bool IsPointInFrustum(const Vector3 &point, float radius = 0.0f);

		VoidCore::Rendering::CameraData GetCameraData(uint32_t width, uint32_t height);
	};
}