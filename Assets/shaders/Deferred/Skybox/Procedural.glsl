#section vertex
#version 450 core
#include "Common.glsl"

layout(location = 0) out vec3 ViewDir;

void main() {
    float x = -1.0 + float((gl_VertexID & 1) << 2);
    float y = -1.0 + float((gl_VertexID & 2) << 1);

    vec4 clipPos = vec4(x, y, 1.0, 1.0);
    vec4 viewPos = U_InvProjection * clipPos;
    viewPos = vec4(viewPos.xy, -1.0, 0.0);
    ViewDir = (U_InvView * viewPos).xyz;

    gl_Position = vec4(x, y, 1.0, 1.0);
}

#section fragment
#version 450 core
layout(location = 0) out vec4 FragColor;
layout(location = 0) in vec3 ViewDir;

layout(std140, binding = 1) uniform MaterialData {
    vec4 ZenithColor;
    vec4 HorizonColor;
    vec4 GroundColor;
};

void main() {
    vec3 dir = normalize(ViewDir);
    float y = dir.y;

    vec3 zenith = vec3(0.15, 0.4, 0.85);
    vec3 horizon = vec3(0.65, 0.75, 0.9);
    vec3 ground = vec3(0.2, 0.18, 0.16);

    vec3 finalColor;
    if (y > 0.0) {
        float factor = pow(y, 0.5);
        finalColor = mix(horizon, zenith, factor);
    } else {
        float factor = pow(-y, 0.4);
        finalColor = mix(horizon, ground, factor);
    }

    FragColor = vec4(finalColor, 1.0);
}
