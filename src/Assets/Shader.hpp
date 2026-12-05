#pragma once
#include <string>
#include "Device/RHI.hpp"
#include "Graphics/Resources/MaterialBuffer.hpp"
#include "Entity/Object.hpp"
std::string get_file_contents(const char *filename);

class Shader : public Object
{
public:
    Shader(const void *data, size_t byteSize, const char *debugName);
    Shader() = default;
    VoidCore::RHI::IShader *GetVS() const { return vs.get(); }
    VoidCore::RHI::IShader *GetFS() const { return fs.get(); }
    const MaterialBuffer &GetMaterialLayout() const { return materialLayout; }
    const std::vector<VoidCore::RHI::VertexBufferLayout> &GetVertexBufferLayout() const { return vertexBuffers; }
    const std::vector<VoidCore::RHI::VertexAttribute> &GetVertexAttributes() const { return vertexAttributes; }

    bool IsValid() const { return vs && fs; }

private:
    VoidCore::RHI::VRef<VoidCore::RHI::IShader> vs;
    VoidCore::RHI::VRef<VoidCore::RHI::IShader> fs;

    std::vector<VoidCore::RHI::VertexAttribute> vertexAttributes;
    std::vector<VoidCore::RHI::VertexBufferLayout> vertexBuffers;

    MaterialBuffer materialLayout;
};
