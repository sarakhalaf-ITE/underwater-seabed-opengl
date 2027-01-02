#version 330 core
in vec3 vPos;
in vec3 vNormal;
in vec2 vUV;
out vec4 FragColor;
uniform int uIndoor;
uniform int uMirror;        // 1 only while drawing the mirror reflection
uniform float uClipZ;

uniform sampler2D uTexture;
uniform vec3 uViewPos, uSunDir, uSunColor;
uniform float uTime, uShininess, uSpecular;
uniform int uMaterial;
uniform vec3 uColor;
in vec3 vLocal;
uniform vec4 uBlobs[24];                     // soft contact shadows: x, z, radius, strength
uniform vec4 uLampPos[2], uLampColor[2];

float hash(vec3 p) { return fract(sin(dot(p, vec3(127.1, 311.7, 74.7))) * 43758.5453); }
float noise(vec3 p) {
    vec3 i = floor(p), f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    return mix(mix(mix(hash(i), hash(i + vec3(1,0,0)), f.x), mix(hash(i + vec3(0,1,0)), hash(i + vec3(1,1,0)), f.x), f.y),
               mix(mix(hash(i + vec3(0,0,1)), hash(i + vec3(1,0,1)), f.x), mix(hash(i + vec3(0,1,1)), hash(i + vec3(1,1,1)), f.x), f.y), f.z);
}

vec3 waterColor(vec3 dir) {
    vec3 deep = vec3(0.01, 0.07, 0.16);
    vec3 mid = vec3(0.04, 0.32, 0.45);
    vec3 top = vec3(0.35, 0.75, 0.82);
    return dir.y > 0.0 ? mix(mid, top, smoothstep(0.0, 0.8, dir.y))
                       : mix(mid, deep, smoothstep(0.0, 0.8, -dir.y));
}

// Blinn-Phong for one light
vec3 shade(vec3 albedo, vec3 N, vec3 V, vec3 L, vec3 color) {
    float diff = max(dot(N, L), 0.0);
    float spec = diff > 0.0 ? pow(max(dot(N, normalize(L + V)), 0.0), uShininess) : 0.0;
    return color * (albedo * diff + vec3(uSpecular * spec));
}

void main() {
    if (uMirror == 1 && vPos.z < uClipZ) discard;   // drop what lies behind the mirror
    vec3 albedo = uColor;
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uViewPos - vPos);
    if (uMaterial == 0 || uMaterial == 6) {
        albedo *= texture(uTexture, vUV).rgb;
        // bump mapping from texture brightness
        float height = dot(texture(uTexture, vUV).rgb, vec3(0.333));
        vec3 dx = dFdx(vPos), dy = dFdy(vPos);
        vec3 r1 = cross(dy, N), r2 = cross(N, dx);
        float det = dot(dx, r1);
        vec3 grad = sign(det) * (dFdx(height) * r1 + dFdy(height) * r2);
        N = normalize(abs(det) * N - (uMaterial == 6 ? 0.22 : 0.04) * grad);
        if (uMaterial == 0 && uIndoor == 0 && vPos.z < 18.0)   // large soft patches break the tiling
            albedo *= mix(vec3(0.80, 0.84, 0.82), vec3(1.06, 1.03, 0.98),
                          smoothstep(0.25, 0.75, noise(vec3(vPos.x * 0.11, 0.0, vPos.z * 0.11))));
        if (uMaterial == 6) {                // algae on rock tops
            albedo *= mix(0.55, 1.0, smoothstep(-0.9, 0.1, vLocal.y));   // darker near the ground
            float moss = smoothstep(0.35, 0.8, N.y + noise(vPos * 2.5) - 0.5);
            albedo = mix(albedo, vec3(0.13, 0.27, 0.16), moss * 0.8);
        }
    } else if (uMaterial == 1 || uMaterial == 7) {             // grouper skin: blotches, bars, spots, pale belly
        float blotch = smoothstep(0.45, 0.62, noise(vLocal * 5.0));
        float bars = smoothstep(0.3, 0.9, sin(vLocal.x * 9.0 + noise(vLocal * 3.0) * 3.0));
        float spots = smoothstep(0.68, 0.76, noise(vLocal * 17.0));
        albedo = mix(albedo, albedo * 0.45, max(blotch, bars * 0.7));
        albedo = mix(albedo, vec3(0.12, 0.07, 0.04), spots);
        albedo = mix(albedo, vec3(0.78, 0.70, 0.52), smoothstep(-0.12, -0.38, vLocal.y) * 0.75);
        if (uMaterial == 7) albedo *= 0.72 + 0.4 * abs(sin(atan(vLocal.y, vLocal.x + 0.2) * 28.0));
    } else if (uMaterial == 2) {             // coral polyps
        albedo *= 0.75 + 0.5 * noise(vLocal * 22.0);
    } else if (uMaterial == 4) {
        albedo *= 0.5 + 0.8 * vUV.y;
    }
    if (dot(N, V) < 0.0) N = -N;             // thin fins and leaves are two-sided

    // hemisphere ambient: bright from the surface, dark from below
    vec3 color = albedo * mix(vec3(0.08, 0.14, 0.20), vec3(0.24, 0.40, 0.48), N.y * 0.5 + 0.5);
    color += shade(albedo, N, V, -uSunDir, uSunColor);     // directional

    for (int i = 0; i < 2; ++i) {            // sector fill lights
        vec3 to = uLampPos[i].xyz - vPos;
        float dl = length(to);
        color += shade(albedo, N, V, to / dl, uLampColor[i].rgb) / (1.0 + 0.07 * dl + 0.02 * dl * dl);
    }
    if (uMaterial == 0 && uIndoor == 0 && vPos.y < 1.2) {
        float shadow = 1.0;
        for (int i = 0; i < 24; ++i)
            if (uBlobs[i].z > 0.0)
                shadow *= 1.0 - uBlobs[i].w * (1.0 - smoothstep(0.3, 1.0, length(vPos.xz - uBlobs[i].xy) / uBlobs[i].z));
        color *= shadow;
    }

    // caustics: moving light patterns on upward surfaces
    vec2 p = vPos.xz * 0.9;
    float a = sin(p.x + uTime * 0.8 + sin(p.y * 1.3 + uTime * 0.6));
    float b = sin(p.y * 1.1 - uTime * 0.7 + sin(p.x * 1.2 - uTime * 0.5));
    float c = pow(1.0 - abs(a + b) * 0.5, 6.0);
    color += albedo * c * 0.15 * max(N.y, 0.0);

    if (uIndoor == 1) {                      // inside the house: warm room lamps, no sun or caustics
        color = albedo * 0.42;
        vec3 lamps[2] = vec3[2](vec3(0.0, 3.1, 30.0), vec3(-0.5, 6.4, 31.0));
        for (int i = 0; i < 2; ++i) {
            vec3 to = lamps[i] - vPos;
            float dl = length(to);
            float level = (vPos.y > 3.58) == (i == 1) ? 1.0 : 0.0;
            color += level * shade(albedo, N, V, to / dl, vec3(0.95, 0.82, 0.62)) / (1.0 + 0.03 * dl * dl);
        }
    }
    if (uIndoor == 0 && vPos.z > 22.0 && N.y < 0.7)   // soft front fill so the village keeps cartoon colors
        color += albedo * vec3(0.34, 0.33, 0.30) * max(-N.z, 0.25);
    float fog = 1.0 - exp(-pow(length(vPos - uViewPos) * 0.028, 2.0));
    color = mix(color, waterColor(-V), clamp(fog, 0.0, 1.0));
    float alpha = 1.0;
    if (uMaterial == 3) {                    // bubble: transparent center, bright rim
        float rim = pow(1.0 - max(dot(N, V), 0.0), 2.0);
        color += vec3(rim * 0.6);
        alpha = 0.12 + 0.6 * rim;
    }
    if (uMaterial == 8) {                    // translucent jellyfish
        float rim = pow(1.0 - abs(dot(N, V)), 2.0);
        color += uColor * (0.25 + rim * 0.5);
        alpha = 0.3 + 0.45 * rim;
    }
    if (uMaterial == 9) {                    // window glass
        float rim = pow(1.0 - abs(dot(N, V)), 3.0);
        color += vec3(0.08 + rim * 0.5);
        alpha = 0.22 + 0.4 * rim;
    }
    FragColor = vec4(color, alpha);
}
