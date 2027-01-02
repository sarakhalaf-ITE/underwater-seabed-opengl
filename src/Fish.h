#pragma once
#include "Flora.h"

// أسماك الهامور وأسراب الأسماك الصغيرة: update للحركة و draw للرسم
class FishSchool {
public:
    explicit FishSchool(HeightFn height);
    void update(float dt, const std::vector<Obstacle>& obstacles);
    void draw(const Shader& shader) const;
    mm::vec3 heroSeat() const;
    float heroYaw() const;                       // بالدرجات
    std::vector<mm::vec3> grouperPositions() const;

private:
    struct Fish {
        mm::vec3 center, color, position, velocity;
        float rx, rz, speed, phase, size, beat, yaw, pitch, bank;
        bool grouper;
    };
    void add(mm::vec3 center, mm::vec3 color, float rx, float rz, float speed, float phase, float size, bool grouper);
    mm::vec3 target(const Fish& f) const;

    HeightFn m_height;
    float m_time = 0;
    std::vector<Fish> m_fish;
    std::unique_ptr<Mesh> m_body, m_jaw, m_fins, m_pectoral, m_mouth, m_sphere, m_details;
};
