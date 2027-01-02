#version 330 core
in vec3 vDir;
out vec4 FragColor;
uniform float uTime;
void main() {
    vec3 d = normalize(vDir);
    float a = atan(d.x, d.z + 0.35);
    float r = (0.5 + 0.5 * sin(a * 14.0 + uTime * 0.35)) * (0.5 + 0.5 * sin(a * 31.0 - uTime * 0.22));
    float fade = smoothstep(-0.15, 0.45, d.y) * (1.0 - smoothstep(0.75, 1.0, d.y));
    FragColor = vec4(0.55, 0.85, 0.9, pow(r, 2.0) * fade * 0.22);
}
