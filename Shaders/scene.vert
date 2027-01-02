#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aUV;
uniform mat4 uModel;
uniform mat4 uViewProj;
uniform int uMaterial;
uniform float uTime, uPhase, uBend;
out vec3 vLocal;
out vec3 vPos;
out vec3 vNormal;
out vec2 vUV;
void main() {
    vec3 p = aPos;
    vLocal = aPos;
    if (uBend > 0.0) {                       // swimming: the tail moves most
        float w = clamp((0.6 - aPos.x) / 1.7, 0.0, 1.0);
        p.z += sin(uPhase + aPos.x * 2.5) * uBend * w * w;
    }
    if (uMaterial == 8) {                    // jellyfish pulsing
        float pulse = sin(uTime * 2.2 + uPhase);
        p.xz *= 1.0 + 0.14 * pulse;
        p.y *= 1.0 - 0.10 * pulse;
    }
    if (uMaterial == 2) {                    // corals move very slightly
        float h = max(aPos.y, 0.0);
        p.x += sin(uTime * 1.1 + uModel[3].x + h * 3.0) * 0.025 * h;
    }
    vec4 world = uModel * vec4(p, 1.0);
    if (uMaterial == 4) {                    // seaweed sways with the current
        float w = aUV.y * aUV.y;
        world.x += sin(uTime * 1.3 + uModel[3].x + aUV.y * 2.0) * 0.35 * w;
        world.z += cos(uTime * 0.9 + uModel[3].z) * 0.2 * w;
    }
    vPos = world.xyz;
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;
    vUV = aUV;
    gl_Position = uViewProj * world;
}
