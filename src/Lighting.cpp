#include "Lighting.h"

void Lighting::apply(const Shader& s, const mm::vec3& camPos, float time) const {
    s.setVec3("uViewPos", camPos);
    s.setFloat("uTime", time);
    s.setVec3("uSunDir", mm::normalize(mm::vec3(-0.45f, -1.0f, -0.3f)));
    s.setVec3("uSunColor", mm::vec3(0.82f, 0.92f, 0.92f));
}
