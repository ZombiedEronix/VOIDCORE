#pragma once
#include "Queue/LightCommand.hpp"

struct LightsBlock
{
    LightCommand lights[64];
    int currentLights = 0;
    float padding[3];

    void AddLight(const LightCommand &info)
    {
        if (currentLights < 64)
        {
            lights[currentLights] = info;
            currentLights++;
        }
    }
    void Clear() { currentLights = 0; }
};

