#include "Assets/AssetRegistry.hpp"
#include "Assets/Shader.hpp"
#include "Assets/MaterialLoader.hpp"
#include "Assets/Texture.hpp"
#include "Assets/Shader.hpp"
#include "Graphics/Material.hpp"
#include "Assets/ResourceManager.hpp"
//================================================================================================

REGISTER_ASSET(Shader, ".vcsp", [](const VoidCore::Assets::File &file) -> Ref<Shader>
               { return new Shader(file.GetData(), file.GetSize(), file.GetPath().c_str()); });

REGISTER_ASSET(Material, ".vcmt", [](const VoidCore::Assets::File &file) -> Ref<Material>
               { return MaterialLoader::LoadBinary(
                     file,
                     [](const std::string &shaderPath) -> Ref<Shader>
                     {
                         return ResourceManager::Load<Shader>(shaderPath);
                     },
                     [](const std::string &texPath, bool srgb) -> Ref<Texture>
                     {
                         return ResourceManager::Load<Texture>(texPath);
                     }); });
