#pragma once
#include "Mesh.h"
#include <memory>
#include <vector>

struct Obstacle { mm::vec3 center, radius; };   // مجسم إهليلجي للتصادم
using HeightFn = float (*)(float, float);

// إخراج نقطة من داخل العائق (تصادم مع مجسم إهليلجي)
inline void pushOut(mm::vec3& p, const Obstacle& o, float margin) {
    const mm::vec3 r(o.radius.x * 1.15f + margin, o.radius.y * 1.15f + margin, o.radius.z * 1.15f + margin);
    mm::vec3 q((p.x - o.center.x) / r.x, (p.y - o.center.y) / r.y, (p.z - o.center.z) / r.z);
    const float l = mm::length(q);
    if (l >= 1.0f || l < 0.0001f) return;
    p = o.center + mm::vec3(q.x * r.x / l, q.y * r.y / l, q.z * r.z / l);
}

// المرجان والأعشاب وشقائق النعمان والأصداف والحصى ونجوم البحر
class Flora {
public:
    Flora(const std::vector<Obstacle>& rocks, HeightFn height);
    void draw(const Shader& shader, const mm::vec3& camera) const;

private:
    enum Kind { BRANCH_A, BRANCH_B, BRANCH_C, TUBES, BRAIN, GRASS, FAN, ANEMONE, SHELL, PEBBLE, STAR, KINDS };
    struct Item { const Mesh* mesh; mm::mat4 model; mm::vec3 position; int material; mm::vec3 color; };
    std::vector<std::unique_ptr<Mesh>> m_meshes;
    std::vector<Item> m_items;
};
