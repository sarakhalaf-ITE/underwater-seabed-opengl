#version 330 core
uniform mat4 uInvViewProj;
out vec3 vDir;
void main() {
    vec2 p = vec2((gl_VertexID << 1) & 2, gl_VertexID & 2) * 2.0 - 1.0;
    vec4 far = uInvViewProj * vec4(p, 1.0, 1.0);
    vDir = far.xyz / far.w;
    gl_Position = vec4(p, 0.0, 1.0);
}
