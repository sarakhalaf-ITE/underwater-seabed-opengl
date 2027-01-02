#include "Environment.h"
#include <cmath>

float Environment::heightAt(float x, float z) {
    const float h = 0.6f * std::sin(0.18f * x) * std::cos(0.15f * z)
                  + 0.15f * std::sin(0.6f * x + 0.4f * z);
    // تسوية الأرض تحت الحي السكني
    const float w = mm::clamp((z - 14.0f) / 4.0f, 0.0f, 1.0f) * mm::clamp((26.0f - std::fabs(x)) / 5.0f, 0.0f, 1.0f);
    // كثبان رملية خلف الحي وعلى جانبيه
    auto dune = [&](float cx, float cz, float r, float top) {
        const float d = std::hypot(x - cx, z - cz) / r;
        return d < 1.0f ? top * (1.0f - d * d) * (1.0f - d * d) : 0.0f;
    };
    // خندق سحيق في أقصى القاع الرملي
    const float edge = mm::clamp(1.0f - std::fabs(z + 43.0f + 2.0f * std::sin(x * 0.15f)) / 4.0f, 0.0f, 1.0f);
    const float trench = -7.0f * edge * edge * (3.0f - 2.0f * edge);
    return h * (1.0f - w) + trench + dune(-27, 38, 10, 2.2f) + dune(27, 37, 11, 2.6f) + dune(3, 47, 9, 1.8f);
}

const char* Environment::sectorName(const mm::vec3& p) {
    if (p.z > 18.0f && std::fabs(p.x) < 24.0f) return "Shell Village";
    if (p.x > 14.0f) return "Coral Reef";
    if (p.x < -14.0f) return "Sea Caves";
    if (p.z < -15.0f) return "Sandy Floor";
    return "Grouper Grounds";
}

void Environment::addRock(float x, float z, float rx, float ry, float rz) {
    m_rocks.push_back({ { x, heightAt(x, z) + ry * 0.6f, z }, { rx, ry, rz } });
}

Environment::Environment()
    : m_ground(Mesh::createTerrain(100.0f, 200, &Environment::heightAt)),
      m_sand(new Texture("Textures/sand.png")),
      m_stone(new Texture("Textures/rock.png")) {
    for (int k = 0; k < 3; ++k) m_rockShapes[k].reset(Mesh::createRock(32, 48, 0.7f + 0.3f * k));
    // قطاع الهامور: الصخور الأصلية ومخابئ
    const float data[][5] = { {-7,-3,1.8f,1.2f,1.5f}, {6,-6,1.2f,2.0f,1.2f}, {9,4,0.9f,0.6f,1.1f},
        {-12,6,2.2f,1.5f,1.8f}, {13,-10,2.6f,2.4f,2.0f}, {-4,-13,3.0f,1.8f,2.2f}, {4,9,0.6f,0.4f,0.7f},
        {-9,-9,1.0f,0.8f,1.2f}, {-10,-13,1.6f,2.8f,1.6f},
        // المرجان
        {17,7,2.0f,1.4f,2.4f}, {30,-8,2.2f,1.6f,2.0f}, {25,13,1.5f,1.0f,1.8f},
        // أطراف الحي السكني
        {-21,35,1.6f,1.2f,1.4f}, {21,34,1.8f,1.4f,1.5f}, {-8,39,1.3f,0.9f,1.1f}, {9,40,2.0f,1.6f,1.6f},
        // القاع الرملي
        {-14,-30,1.2f,0.7f,1.4f}, {15,-27,1.5f,0.9f,1.2f},
        // صخور صغيرة طبيعية
        {2,-20,1.1f,0.7f,0.9f}, {3.6f,-21.2f,0.6f,0.45f,0.7f}, {0.8f,-18.9f,0.45f,0.3f,0.5f},
        // أبراج صخرية في قطاع الكهوف
        {-34,8,2.2f,5.0f,2.2f}, {-18,-13,1.6f,3.5f,1.6f}, {-33,-12,2.8f,4.0f,2.6f}, {-17,11,1.8f,2.6f,1.8f} };
    for (const auto& d : data) addRock(d[0], d[1], d[2], d[3], d[4]);
    // الكهف: أقواس متتالية تشكل ممرا يمكن السباحة داخله
    for (int arch = 0; arch < 5; ++arch) {
        float z = -8.0f + arch * 2.4f;
        for (int k = 0; k <= 8; ++k) {
            float a = 3.14159f * k / 8, x = -25.0f + 3.8f * std::cos(a);
            float grow = 1.0f + 0.2f * std::sin(float(k * 3 + arch * 5));
            m_rocks.push_back({ { x, heightAt(x, z) + 3.8f * std::sin(a), z }, { 1.0f * grow, 1.0f * grow, 1.4f } });
        }
    }
    m_flora.reset(new Flora(m_rocks, &Environment::heightAt));
    m_fish.reset(new FishSchool(&Environment::heightAt));
    m_bubbles.reset(new Bubbles(&Environment::heightAt));
    m_village.reset(new Village());
    m_fishObstacles = m_rocks;
    m_fishObstacles.push_back({ { 0, 4, 31 }, { 6, 6, 6 } });   // لا تدخل الأسماك البيوت
    m_fishObstacles.push_back({ { -14, 4, 29 }, { 3, 7, 3 } });
    m_fishObstacles.push_back({ { 14, 4.5f, 29 }, { 5.5f, 4.5f, 5.5f } });
}

void Environment::update(float dt) {
    m_fish->update(dt, m_fishObstacles);
    m_village->update(dt);
    m_bubbles->update(dt);
}

void Environment::draw(const Shader& s, const mm::vec3& camera) const {
    s.setInt("uTexture", 0);
    s.setFloat("uBend", 0.0f);

    // ظلال ناعمة تحت الأسماك والصخور
    float blobs[24 * 4] = {};
    int n = 0;
    auto blob = [&](float x, float z, float radius, float strength) {
        if (n >= 24) return;
        blobs[n * 4] = x; blobs[n * 4 + 1] = z; blobs[n * 4 + 2] = radius; blobs[n * 4 + 3] = strength;
        ++n;
    };
    blob(0, 31, 8.5f, 0.45f);
    blob(-14, 29, 4.5f, 0.45f);
    if (m_village->hasModelHouse()) blob(14, 29, 8.0f, 0.35f);
    for (const mm::vec3& p : m_fish->grouperPositions()) blob(p.x, p.z, 1.8f, 0.3f);
    for (const Obstacle& r : m_rocks) blob(r.center.x, r.center.z, r.radius.x * 1.8f, 0.45f);
    s.setVec4Array("uBlobs", blobs, 24);

    // ضوء خافت ملون لقطاعي المرجان والكهوف
    const float lampPos[8] = { 24, 5, 0, 0,   -25, 2.5f, -3, 0 };
    const float lampColor[8] = { 0.55f, 0.38f, 0.38f, 0,   0.10f, 0.45f, 0.42f, 0 };
    s.setVec4Array("uLampPos", lampPos, 2);
    s.setVec4Array("uLampColor", lampColor, 2);

    const mm::mat4 one(1.0f);
    m_sand->bind(0);
    drawPart(s, *m_ground, one, TEXTURED, mm::vec3(1.0f), 8.0f, 0.05f);
    m_stone->bind(0);
    for (size_t k = 0; k < m_rocks.size(); ++k) {
        const Obstacle& r = m_rocks[k];
        mm::mat4 model = mm::rotateY(mm::translate(one, r.center), k % 2 ? 3.14159f : 0.0f);
        drawPart(s, *m_rockShapes[k % 3], mm::scale(model, r.radius), ROCK,
                 r.center.x < -16.0f ? mm::vec3(0.72f, 0.82f, 0.90f) : mm::vec3(0.95f, 0.92f, 0.86f), 16.0f, 0.08f);
    }

    m_village->draw(s);
    m_flora->draw(s, camera);
    m_fish->draw(s);
    m_village->drawMirror(s, camera);
    m_village->drawGlass(s);
    m_bubbles->draw(s, camera); // الشفاف يرسم أخيرا
}
