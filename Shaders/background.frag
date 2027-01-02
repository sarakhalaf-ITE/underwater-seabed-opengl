#version 330 core
in vec3 vDir;
out vec4 FragColor;
vec3 waterColor(vec3 dir) {
    vec3 deep = vec3(0.01, 0.07, 0.16);
    vec3 mid = vec3(0.04, 0.32, 0.45);
    vec3 top = vec3(0.35, 0.75, 0.82);
    return dir.y > 0.0 ? mix(mid, top, smoothstep(0.0, 0.8, dir.y))
                       : mix(mid, deep, smoothstep(0.0, 0.8, -dir.y));
}
void main() { FragColor = vec4(waterColor(normalize(vDir)), 1.0); }
