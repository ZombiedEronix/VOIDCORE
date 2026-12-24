#pragma once
#include "Vector4.hpp"

struct LightCommand
{
    VoidCore::Vector4 Position = VoidCore::Vector4(0,0,0,1);
    VoidCore::Vector4 Color = VoidCore::Vector4(1);
    VoidCore::Vector4 Rotation;
};