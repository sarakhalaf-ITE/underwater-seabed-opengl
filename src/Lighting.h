#pragma once
#include "Shader.h"
#include "MiniMath.h"

// إضاءة الشمس القادمة من سطح الماء
class Lighting {
public:
    void apply(const Shader& shader, const mm::vec3& camPos, float time) const;
};
