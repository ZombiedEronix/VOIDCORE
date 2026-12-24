// #include "Assets/AssetRegistry.hpp"
// #include "Shader.hpp"
// #include "Graphics/Mesh.hpp"
// #include "Mesh/OBJ/OBJImporter.hpp"
// #include "MaterialLoader.hpp"
// #include "Assets/Texture.hpp"
// #include "Assets/Shader.hpp"
// #include "Graphics/Material.hpp"
// #include "ResourceManager.hpp"

// REGISTER_ASSET_LOADER(Shader, ".vcsp", [](const VoidCore::Assets::File &file) -> Ref<Shader>
                    //   { return new Shader(file.GetData(), file.GetSize(), file.GetPath().c_str()); });

// REGISTER_ASSET_LOADER(Mesh, ".obj", [](const VoidCore::Assets::File &file) -> Ref<Mesh>
//                       {
//     std::vector<Vertex> vertices;
//     std::vector<unsigned int> indices;

//     std::istringstream stream(file.AsString(), std::ios::binary);
//     if (OBJImporter::LoadOBJStream(stream, vertices, indices))
//         return new Mesh(vertices, indices);
    // return nullptr; });

// REGISTER_ASSET_LOADER(Material, ".vcmt", [](const VoidCore::Assets::File &file) -> Ref<Material>
//                       { return MaterialLoader::LoadBinary(
//                             file,
//                             [](const std::string &shaderPath) -> Ref<Shader>
//                             {
//                                 return ResourceManager::Load<Shader>(shaderPath);
//                             },
//                             [](const std::string &texPath, bool srgb) -> Ref<Texture>
//                             {
//                                 return ResourceManager::Load<Texture>(texPath);
//                             }); });
