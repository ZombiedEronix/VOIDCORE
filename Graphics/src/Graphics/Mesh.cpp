#include "Mesh.hpp"
#include "Device/RHI.hpp"

using namespace VoidCore::RHI;

Mesh::Mesh(const std::vector<Vertex> &vertices, const std::vector<uint32_t> &indices)
{
    using namespace VoidCore::RHI;
    auto &device = GetDevice();

    BufferDesc vb;
    vb.size = vertices.size() * sizeof(Vertex);
    vb.usage = BufferUsage::Vertex;
    vb.memory = MemoryType::Static;
    vb.initialData = vertices.data();
    vb.debugName = "MeshVB";
    vertexBuffer = device.CreateBuffer(vb);

    BufferDesc ib;
    ib.size = indices.size() * sizeof(uint32_t);
    ib.usage = BufferUsage::Index;
    ib.memory = MemoryType::Static;
    ib.initialData = indices.data();
    ib.debugName = "MeshIB";
    indexBuffer = device.CreateBuffer(ib);

    vertexCount = static_cast<int>(vertices.size());
    indexCount = static_cast<unsigned int>(indices.size());

    boundingRadius = 0.0f;
    if (!vertices.empty())
    {
        VoidCore::Vector3 minBox = vertices[0].position;
        VoidCore::Vector3 maxBox = vertices[0].position;
        for (const auto &v : vertices)
        {
            minBox = VoidCore::Vector3::Min(minBox, v.position);
            maxBox = VoidCore::Vector3::Max(maxBox, v.position);
        }
        VoidCore::Vector3 center = (minBox + maxBox) * 0.5f;
        for (const auto &v : vertices)
        {
            float dist = VoidCore::Vector3::Distance(v.position, center);
            if (dist > boundingRadius)
            {
                boundingRadius = dist;
            }
        }
    }
}

int Mesh::GetVertexCount() const
{
    return vertexCount;
}

int Mesh::GetIndexCount() const
{
    return indexCount;
}