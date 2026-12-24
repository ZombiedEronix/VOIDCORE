#pragma once
#include <Matrix4x4.hpp>
#include "Graphics/Queue/LightCommand.hpp"

struct ShaderBlock
{
    VoidCore::Matrix4x4 U_Projection;
    VoidCore::Matrix4x4 U_View;
    VoidCore::Matrix4x4 U_InvProj;
    VoidCore::Matrix4x4 U_InvView;
    VoidCore::Matrix4x4 U_OrthoProjection;
    float U_Time;
    float U_DeltaTime;
    float U_ScreenWidth;
    float U_ScreenHeight;
};