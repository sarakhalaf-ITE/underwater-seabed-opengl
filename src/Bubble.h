#pragma once
#include "Flora.h"

// العناصر الشفافة: فقاعات وقناديل بحر، ترسم من الأبعد إلى الأقرب
class Bubbles {
public:
    explicit Bubbles(HeightFn height);
    void update(float dt);
    void draw(const Shader& shader, const mm::vec3& camera) const;

private:
    struct Bubble { mm::vec3 origin; float y, speed, size; };
    std::vector<Bubble> m_bubbles;
    std::vector<mm::vec3> m_jellies;
    float m_time = 0;
    std::unique_ptr<Mesh> m_sphere, m_bell;
};
