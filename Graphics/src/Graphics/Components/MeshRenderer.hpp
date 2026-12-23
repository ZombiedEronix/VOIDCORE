#pragma once

#include "Graphics/Renderer.hpp"
#include "Components/System/Transform.hpp"
#include "Graphics/Material.hpp"
#include "Graphics/Vertex.hpp"
#include "Graphics/Mesh.hpp"
#include "GarbageCollector/Ref.hpp"


#include "Matrix4x4.hpp"

namespace VoidCore::Rendering
{
	class Renderer;
}

namespace VoidCore
{
	class MeshRenderer : public Behaviour
	{
	public:
		Ref<const Mesh> mesh;
		Ref<Material> material;

		MeshRenderer();
		VoidCore::Matrix4x4 Matrix() const;
		void SetMesh(Ref<Mesh> meshPtr);
		void Render(Rendering::Renderer &renderer);
	};
}