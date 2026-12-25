#include "MeshRenderer.hpp"
#include "GameObject.hpp"
#include "Graphics/Renderer.hpp"
#include "Matrix4x4.hpp"

#include "Vector3.hpp"
using namespace VoidCore::Rendering;
using namespace VoidCore;
namespace VoidCore
{
	MeshRenderer::MeshRenderer() {}

	Matrix4x4 MeshRenderer::Matrix() const
	{
		auto* tr = gameObject->transform;
		return Matrix4x4::Translate(tr->GetPosition())
			* Matrix4x4::Rotate(Quaternion::AngleAxis(tr->GetRotation().y, Vector3::Up()))
			* Matrix4x4::Scale(tr->GetScale());
	}


	void MeshRenderer::SetMesh(Ref<Mesh> meshPtr)
	{
		mesh = meshPtr;
	}

	void MeshRenderer::Render(Renderer &renderer)
	{
		if (material && mesh)
		{
			renderer.Submit(mesh, material, this->gameObject->transform->WorldMatrix());
		}
	}
}