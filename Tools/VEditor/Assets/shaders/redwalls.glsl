#version 450 core
layout(location = 0) out vec2 TexCoords;

void main() {
    float x = -1.0 + float((gl_VertexID & 1) << 2);
    float y = -1.0 + float((gl_VertexID & 2) << 1);
    TexCoords = vec2(x * 0.5 + 0.5, y * 0.5 + 0.5);
    gl_Position = vec4(x, y, 0.0, 1.0);
}

#section fragment
#version 450 core
layout(location = 0) out vec4 FragColor;
layout(location = 0) in vec2 TexCoords;

layout(std140, binding = 0) uniform FrameBlock {
    mat4 U_Projection;
    mat4 U_View;
    mat4 U_InvProj;
    mat4 U_InvView;
    mat4 U_OrthoProjection;
    float U_Time;
    float U_DeltaTime;
    vec2 U_ScreenSize;
};

#define iTime U_Time
#define iResolution vec3(U_ScreenSize, 1.0)

float hash12(vec2 p) {
    vec3 p3  = fract(vec3(p.xyx) * 0.1031);
    p3 += dot(p3, p3.yzx + 33.33);
    return fract((p3.x + p3.y) * p3.z);
}

float noise(vec2 p) {
    vec2 i = floor(p);
    vec2 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    float a = hash12(i);
    float b = hash12(i + vec2(1.0, 0.0));
    float c = hash12(i + vec2(0.0, 1.0));
    float d = hash12(i + vec2(1.0, 1.0));
    return mix(mix(a, b, f.x), mix(c, d, f.x), f.y);
}

float fbm(vec2 p) {
    float v = 0.0;
    float a = 0.5;
    for (int i = 0; i < 4; i++) {
        v += a * noise(p);
        p *= 2.02;
        a *= 0.5;
    }
    return v;
}

float bayer4x4(vec2 pos) {
    int x = int(mod(pos.x, 4.0));
    int y = int(mod(pos.y, 4.0));
    int index = x + y * 4;
    if (index == 0) return 0.0/16.0;
    if (index == 1) return 8.0/16.0;
    if (index == 2) return 2.0/16.0;
    if (index == 3) return 10.0/16.0;
    if (index == 4) return 12.0/16.0;
    if (index == 5) return 4.0/16.0;
    if (index == 6) return 14.0/16.0;
    if (index == 7) return 6.0/16.0;
    if (index == 8) return 3.0/16.0;
    if (index == 9) return 11.0/16.0;
    if (index == 10) return 1.0/16.0;
    if (index == 11) return 9.0/16.0;
    if (index == 12) return 15.0/16.0;
    if (index == 13) return 7.0/16.0;
    if (index == 14) return 13.0/16.0;
    return 5.0/16.0;
}

void main() {
    vec2 fragCoord = TexCoords * iResolution.xy;

    float resY = 256.0;
    float pxSize = max(1.0, floor(iResolution.y / resY));
    vec2 pCoord = floor(fragCoord / pxSize);
    vec2 pRes = floor(iResolution.xy / pxSize);

    float aspect = pRes.x / pRes.y;
    vec2 uv = pCoord / pRes;
    float x = (uv.x - 0.5) * (aspect / 1.333) + 0.5;
    float y = uv.y;

    float horizon = 0.515;
    float dy = clamp((horizon - y) / horizon, 0.0, 1.0);
    float z = 1.0 / (dy + 0.08);

    vec3 col = vec3(0.0);

    if (y >= horizon) {
        float skyH = (y - horizon) / (1.0 - horizon);
        vec2 cloudUV = vec2(x * 3.0 + iTime * 0.015, skyH * 2.5 - iTime * 0.005);
        float c = fbm(cloudUV + fbm(cloudUV * 1.6));
        float glow = smoothstep(0.42, 0.98, skyH) * smoothstep(0.32, 0.85, c);
        float rightGlow = smoothstep(0.48, 0.95, skyH) * smoothstep(0.2, 0.9, x) * 0.45;
        col = mix(vec3(0.015, 0.005, 0.005), vec3(0.38, 0.04, 0.03), clamp(glow + rightGlow, 0.0, 1.0));
    } else {
        float bankJitter = (noise(vec2(y * 120.0, 2.0)) - 0.5) * 0.015;
        float leftUpper = mix(0.22, 0.01, clamp((horizon - y) / (horizon - 0.27), 0.0, 1.0));
        float leftLower = mix(0.01, 0.82, clamp((0.27 - y) / 0.27, 0.0, 1.0));
        float leftBank = (y > 0.27) ? leftUpper : leftLower;
        leftBank += bankJitter;

        float rightUpper = mix(0.38, 0.58, clamp((horizon - y) / (horizon - 0.35), 0.0, 1.0));
        float rightLower = mix(0.58, 1.25, clamp((0.35 - y) / 0.16, 0.0, 1.0));
        float rightBank = (y > 0.35) ? rightUpper : rightLower;
        rightBank += bankJitter;

        bool inRiver = (x > leftBank) && (x < rightBank);
        vec2 texUV = vec2((x - 0.5) * z * 2.2, z * 1.4);

        if (inRiver) {
            vec2 wUV = vec2(texUV.x * 16.0, texUV.y * 28.0 - iTime * 1.4);
            float w1 = fbm(wUV * vec2(0.6, 1.8));
            float w2 = hash12(floor(wUV * vec2(2.5, 4.0)));
            float ripple = w1 * 0.72 + w2 * 0.28;

            vec3 deepWater = vec3(0.11, 0.15, 0.24);
            vec3 brightWater = vec3(0.55, 0.62, 0.76);
            col = mix(deepWater, brightWater, smoothstep(0.32, 0.78, ripple));
            col *= mix(0.55, 1.0, smoothstep(0.0, 0.12, horizon - y));
        } else {
            vec2 gUV = vec2(texUV.x * 18.0, texUV.y * 24.0);
            float g1 = noise(floor(gUV * vec2(1.2, 2.5)));
            float g2 = hash12(floor(gUV * vec2(3.5, 5.0)));
            float dirt = g1 * 0.65 + g2 * 0.35;

            vec3 darkDirt = vec3(0.05, 0.04, 0.025);
            vec3 lightDirt = vec3(0.42, 0.36, 0.24);
            col = mix(darkDirt, lightDirt, smoothstep(0.25, 0.80, dirt));
        }

        float horizonDark = smoothstep(0.06, 0.0, horizon - y);
        col = mix(col, vec3(0.02, 0.015, 0.01), horizonDark * 0.65);
    }

    float bx = (x - 0.30);
    float by = (y - horizon);
    if (abs(bx) < 0.20 && by >= -0.015 && by < 0.068) {
        float distFromCenter = abs(bx);
        float steps = floor((distFromCenter - 0.095) * 45.0) * 0.014;
        float topEdge = 0.066 - max(0.0, steps);

        if (by < topEdge) {
            float brick = noise(floor(vec2(bx * 260.0, by * 340.0)));
            float grain = hash12(floor(vec2(bx * 520.0, by * 520.0)));
            float stone = brick * 0.6 + grain * 0.4;
            col = mix(vec3(0.10, 0.08, 0.05), vec3(0.40, 0.34, 0.22), stone);

            vec2 archUV = vec2(bx / 0.092, (by + 0.015) / 0.052);
            if (length(archUV) < 1.0) {
                col = vec3(0.015, 0.012, 0.015);
            }
        }
    }

    vec2 bushUV = vec2((x - 0.03) / 0.11, (y - horizon) / 0.11);
    float bushNoise = noise(floor(vec2(x * 180.0, y * 180.0)));
    if (y >= horizon - 0.01 && length(bushUV) < 0.95 + bushNoise * 0.25) {
        float leaf = hash12(floor(vec2(x * 320.0, y * 320.0)));
        col = mix(vec3(0.02, 0.02, 0.015), vec3(0.18, 0.16, 0.11), bushNoise * leaf * 1.4);
    }

    float tx = x - 0.91;
    float ty = y - horizon;
    if (abs(tx) < 0.008 && ty >= -0.01 && ty < 0.06) {
        col = vec3(0.14, 0.12, 0.08);
    }
    if (ty >= 0.045 && ty < 0.36) {
        float hNorm = (ty - 0.045) / 0.315;
        float maxRadius = 0.088 * sin(pow(hNorm, 0.65) * 3.14159);
        float wind = sin(iTime * 1.6 + ty * 25.0) * 0.002;
        float leafCluster = noise(floor(vec2((tx + wind) * 180.0, ty * 220.0)));
        float leafSpeck = hash12(floor(vec2((tx + wind) * 360.0, ty * 360.0)));

        if (abs(tx + wind) < maxRadius + (leafCluster - 0.5) * 0.025) {
            if (leafCluster * 0.6 + leafSpeck * 0.4 > 0.34) {
                float shade = smoothstep(-0.06, 0.06, tx) * 0.4 + 0.6;
                col = mix(vec3(0.08, 0.08, 0.06), vec3(0.46, 0.44, 0.35), leafSpeck) * shade;
            }
        }
    }

    float dither = (bayer4x4(pCoord) - 0.5) * (1.0 / 22.0);
    col = floor((col + dither) * 22.0) / 22.0;

    float grid = 0.93 + 0.07 * sin(fragCoord.x * 1.5) * sin(fragCoord.y * 1.5);
    col *= grid;

    FragColor = vec4(clamp(col, 0.0, 1.0), 1.0);
}
