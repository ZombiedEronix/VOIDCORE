#include "Assets/ResourceManager.hpp"
#include "Graphics/Mesh.hpp"
#include "Graphics/Vertex.hpp"
#include "OBJImporter.hpp"

REGISTER_ASSET(Mesh, ".obj", [](const VoidCore::Assets::File &file) -> Ref<Mesh>
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    std::istringstream stream(file.AsString(), std::ios::binary);
    if (OBJImporter::LoadOBJStream(stream, vertices, indices))
        return new Mesh(vertices, indices);
    return nullptr; 
});
