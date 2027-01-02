#pragma once
#include "Bubble.h"
#include "Fish.h"
#include "Flora.h"
#include "House.h"
#include "Texture.h"
#include <memory>

// قاع البحر بقطاعاته الأربعة
class Environment {
public:
    Environment();
    void update(float dt);
    void draw(const Shader& shader, const mm::vec3& camera) const;
    static float heightAt(float x, float z);
    Village& village() { return *m_village; }
    static const char* sectorName(const mm::vec3& p);

    const std::vector<Obstacle>& colliders() const { return m_rocks; }
    mm::vec3 heroSeat() const { return m_fish->heroSeat(); }
    float heroYaw() const { return m_fish->heroYaw(); }

private:
    void addRock(float x, float z, float rx, float ry, float rz);

    std::vector<Obstacle> m_rocks, m_fishObstacles;
    std::unique_ptr<Village> m_village;
    std::unique_ptr<Mesh> m_ground;
    std::unique_ptr<Mesh> m_rockShapes[3];   // أشكال متعددة لمنع التكرار
    std::unique_ptr<Texture> m_sand, m_stone;
    std::unique_ptr<Flora> m_flora;
    std::unique_ptr<FishSchool> m_fish;
    std::unique_ptr<Bubbles> m_bubbles;
};
