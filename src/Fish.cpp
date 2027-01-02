#include "Fish.h"
#include <algorithm>
#include <cmath>
#include <random>

namespace {
struct Ring { float x, top, bottom, width; };

void stitch(std::vector<unsigned int>& idx, int rows, int cols) {
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) {
            unsigned int a = r * (cols + 1) + c, b = a + cols + 1;
            idx.insert(idx.end(), { a, b, a + 1, a + 1, b, b + 1 });
        }
}

// جسم انسيابي من مقاطع بيضوية مع تنعيم Catmull-Rom
Mesh* loft(const std::vector<Ring>& k) {
    const int sub = 6, sides = 32, last = static_cast<int>(k.size()) - 1;
    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    for (int s = 0; s <= last * sub; ++s) {
        int i = std::min(s / sub, last - 1);
        float t = float(s - i * sub) / sub;
        const Ring &p0 = k[std::max(i - 1, 0)], &p1 = k[i], &p2 = k[i + 1], &p3 = k[std::min(i + 2, last)];
        auto cr = [t](float a, float b, float c, float d) {
            return 0.5f * (2 * b + (c - a) * t + (2 * a - 5 * b + 4 * c - d) * t * t + (3 * b - a - 3 * c + d) * t * t * t);
        };
        float x = cr(p0.x, p1.x, p2.x, p3.x), top = cr(p0.top, p1.top, p2.top, p3.top);
        float bot = cr(p0.bottom, p1.bottom, p2.bottom, p3.bottom), w = cr(p0.width, p1.width, p2.width, p3.width);
        float cy = (top + bot) * 0.5f, ry = (top - bot) * 0.5f;
        for (int c = 0; c <= sides; ++c) {
            float a = 6.2831853f * c / sides, sn = std::sin(a), cs = std::cos(a);
            v.push_back({ { x, cy + ry * sn, w * cs }, mm::normalize({ 0.0f, sn * w, cs * ry + 0.0001f }),
                          { float(c) / sides, float(s) / (last * sub) } });
        }
    }
    stitch(idx, last * sub, sides);
    // إغلاق الطرفين
    for (int end = 0; end < 2; ++end) {
        unsigned int first = end ? last * sub * (sides + 1) : 0, mid = static_cast<unsigned int>(v.size());
        const Ring& r = end ? k.back() : k.front();
        v.push_back({ { r.x, (r.top + r.bottom) * 0.5f, 0 }, { end ? 1.0f : -1.0f, 0, 0 }, { 0, 0 } });
        for (int c = 0; c < sides; ++c) idx.insert(idx.end(), { mid, first + c, first + c + 1 });
    }
    return new Mesh(v, idx);
}

// زعنفة: مروحة مثلثات من نقطة القاعدة
void fin(std::vector<Vertex>& v, std::vector<unsigned int>& idx, const std::vector<mm::vec2>& pts) {
    unsigned int base = static_cast<unsigned int>(v.size());
    for (const mm::vec2& p : pts) v.push_back({ { p.x, p.y, 0 }, { 0, 0, 1 }, { p.x, p.y } });
    for (unsigned int k = 1; k + 1 < pts.size(); ++k) idx.insert(idx.end(), { base, base + k, base + k + 1 });
}
}

FishSchool::FishSchool(HeightFn height) : m_height(height) {
    // رأس كبير وجسم ممتلئ وذنب ضيق (الرأس باتجاه +x)
    m_body.reset(loft({ {-1.10f, .13f, -.13f, .04f}, {-.88f, .15f, -.14f, .07f}, {-.55f, .30f, -.27f, .15f},
        {-.15f, .46f, -.38f, .23f}, {.25f, .49f, -.40f, .26f}, {.60f, .40f, -.30f, .24f},
        {.90f, .25f, -.14f, .18f}, {1.10f, .09f, -.04f, .11f}, {1.15f, .04f, -.01f, .06f} }));
    // الفك السفلي البارز
    m_jaw.reset(loft({ {.45f, -.12f, -.37f, .20f}, {.80f, -.09f, -.31f, .18f}, {1.08f, -.08f, -.21f, .12f},
        {1.22f, -.07f, -.14f, .05f} }));
    m_mouth.reset(loft({ {.62f, -.10f, -.14f, .25f}, {.90f, -.07f, -.11f, .20f}, {1.12f, -.04f, -.08f, .12f},
        {1.19f, -.05f, -.08f, .05f} }));

    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    // ظهرية: أشواك في الأمام ثم جزء خلفي مستدير
    fin(v, idx, { {0, .35f}, {.55f, .38f}, {.45f, .66f}, {.36f, .55f}, {.26f, .70f}, {.16f, .57f}, {.05f, .69f},
                  {-.05f, .55f}, {-.18f, .66f}, {-.38f, .62f}, {-.55f, .50f}, {-.72f, .18f} });
    fin(v, idx, { {-.95f, 0}, {-1.05f, .13f}, {-1.35f, .34f}, {-1.55f, .22f}, {-1.62f, 0},
                  {-1.55f, -.22f}, {-1.35f, -.33f}, {-1.05f, -.13f} });                      // ذيل مستدير
    fin(v, idx, { {-.40f, -.25f}, {-.30f, -.34f}, {-.48f, -.55f}, {-.68f, -.48f}, {-.75f, -.18f} }); // شرجية
    fin(v, idx, { {.40f, -.33f}, {.30f, -.60f}, {.10f, -.55f}, {.12f, -.36f} });              // حوضية
    m_fins.reset(new Mesh(v, idx));
    v.clear(); idx.clear();
    fin(v, idx, { {0, 0}, {-.08f, .16f}, {-.28f, .20f}, {-.44f, .08f}, {-.42f, -.10f}, {-.25f, -.17f}, {-.06f, -.09f} });
    m_pectoral.reset(new Mesh(v, idx));
    m_sphere.reset(Mesh::createRock(14, 20, 0.0f));

    // تفاصيل الرأس: خط الغلاصم والشفة العليا (أنابيب رفيعة على الجانبين)
    v.clear(); idx.clear();
    auto line = [&](std::vector<mm::vec3> pts, float r) {
        for (size_t k = 0; k + 1 < pts.size(); ++k) {
            unsigned int base = static_cast<unsigned int>(v.size());
            for (int e = 0; e < 2; ++e)
                for (int c = 0; c <= 6; ++c) {
                    float a = 6.2831853f * c / 6;
                    mm::vec3 n(std::cos(a), std::sin(a), 0);
                    v.push_back({ pts[k + e] + n * r, n, { 0, 0 } });
                }
            for (unsigned int c = 0; c < 6; ++c)
                idx.insert(idx.end(), { base + c, base + 7 + c, base + c + 1, base + c + 1, base + 7 + c, base + 8 + c });
        }
    };
    for (float z : { -1.0f, 1.0f }) {
        line({ {.52f, .28f, z * .215f}, {.44f, .10f, z * .252f}, {.43f, -.08f, z * .250f}, {.52f, -.22f, z * .222f} }, .014f);
        line({ {.66f, -.10f, z * .235f}, {.88f, -.055f, z * .19f}, {1.08f, -.02f, z * .12f}, {1.17f, -.01f, z * .045f} }, .028f);
    }
    m_details.reset(new Mesh(v, idx));

    std::mt19937 rng(7);
    auto rnd = [&rng](float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng); };
    add({ 0, 3.0f, 4 }, { 0.62f, 0.40f, 0.20f }, 5.0f, 3.5f, 0.22f, 1.3f, 1.8f, true);   // الرئيسية
    const mm::vec3 skins[] = { {0.55f, 0.36f, 0.20f}, {0.45f, 0.42f, 0.24f}, {0.66f, 0.33f, 0.20f} };
    for (int k = 0; k < 6; ++k)
        add({ rnd(-9, 9), rnd(1.8f, 4.5f), rnd(-11, 6) }, skins[k % 3], rnd(3, 8), rnd(3, 7),
            rnd(0.14f, 0.3f) * (k % 2 ? 1 : -1), rnd(0, 6.28f), rnd(0.55f, 1.15f), true);
    // أسراب: المرجان (سربان)، الكهوف، القاع الرملي
    const mm::vec3 homes[] = { {22, 3.5f, -2}, {27, 2.5f, 6}, {-24, 1.8f, -3}, {0, 2.5f, -27}, {0, 5.5f, 20} };
    const mm::vec3 tints[] = { {1.0f, 0.75f, 0.1f}, {1.0f, 0.35f, 0.45f}, {0.45f, 0.75f, 0.85f}, {0.25f, 0.65f, 0.95f}, {1.0f, 0.55f, 0.15f} };
    for (int g = 0; g < 5; ++g)
        for (int k = 0; k < 14; ++k)
            add(homes[g] + mm::vec3(rnd(-1, 1), rnd(-0.7f, 0.7f), rnd(-1, 1)), tints[g],
                g == 2 ? 0.8f : rnd(3.5f, 5.5f), g == 2 ? 8.0f : rnd(3, 4.5f),
                g % 2 ? -0.45f : 0.5f, k * 0.14f + rnd(-0.05f, 0.05f), rnd(0.16f, 0.3f), false);
}

void FishSchool::add(mm::vec3 center, mm::vec3 color, float rx, float rz, float speed, float phase, float size, bool grouper) {
    Fish f{ center, color, {}, {}, rx, rz, speed, phase, size, phase * 3.0f, 0, 0, 0, grouper };
    f.position = target(f);
    m_fish.push_back(f);
}

mm::vec3 FishSchool::target(const Fish& f) const {
    const float a = f.phase;
    return f.center + mm::vec3(f.rx * std::cos(a) + 0.6f * std::sin(a * 3.0f + f.size * 9.0f),
                               0.5f * std::sin(a * 2.3f + f.size * 5.0f),
                               f.rz * std::sin(a) + 0.5f * std::sin(a * 2.0f));
}

void FishSchool::update(float dt, const std::vector<Obstacle>& obstacles) {
    if (dt <= 0.0f) return;
    m_time += dt;
    for (Fish& f : m_fish) {
        // تسارع ثم انزلاق: السرعة تتغير مع الزمن
        f.phase += f.speed * (1.0f + 0.5f * std::sin(m_time * 0.7f + f.size * 20.0f)) * dt;
        mm::vec3 wish = (target(f) - f.position) * 1.5f;
        f.velocity += (wish - f.velocity) * (1.0f - std::exp(-3.0f * dt));
        mm::vec3 p = f.position + f.velocity * dt;
        for (const Obstacle& o : obstacles) pushOut(p, o, f.size * 0.8f);
        p.y = std::max(p.y, m_height(p.x, p.z) + 0.65f * f.size + 0.2f);
        const mm::vec3 moved = p - f.position;
        f.position = p;
        const float speed = mm::length(moved) / dt;
        if (speed > 0.05f) {
            const float k = 1.0f - std::exp(-4.0f * dt);
            float turn = std::remainder(std::atan2(-moved.z, moved.x) - f.yaw, 6.2831853f);
            f.yaw += turn * k;
            float pitch = mm::clamp(std::atan2(moved.y, std::hypot(moved.x, moved.z)), -0.5f, 0.5f);
            f.pitch += (pitch - f.pitch) * k;
            f.bank += (mm::clamp(-turn * 0.6f, -0.35f, 0.35f) - f.bank) * k;   // ميلان عند الانعطاف
        }
        f.beat += dt * ((f.grouper ? 2.0f : 8.0f) + std::min(speed, 4.0f) * 2.0f);
    }
}

mm::vec3 FishSchool::heroSeat() const {
    const Fish& f = m_fish.front();
    return f.position + mm::vec3(-std::cos(f.yaw) * 1.2f, 1.9f, std::sin(f.yaw) * 1.2f);
}
float FishSchool::heroYaw() const { return mm::degrees(-m_fish.front().yaw); }

std::vector<mm::vec3> FishSchool::grouperPositions() const {
    std::vector<mm::vec3> out;
    for (const Fish& f : m_fish)
        if (f.grouper) out.push_back(f.position);
    return out;
}

void FishSchool::draw(const Shader& s) const {
    for (const Fish& f : m_fish) {
        mm::mat4 m = mm::translate(mm::mat4(1.0f), f.position);
        m = mm::rotateY(m, f.yaw + 0.05f * std::sin(f.beat + 1.5f));   // تمايل الرأس
        m = mm::rotateZ(m, f.pitch);
        m = mm::rotateX(m, f.bank);
        m = mm::scale(m, mm::vec3(f.size, f.size, f.size * (f.grouper ? 1.0f : 0.7f)));
        const int skin = f.grouper ? GROUPER : PLAIN;

        s.setFloat("uPhase", f.beat);
        s.setFloat("uBend", 0.22f);
        drawPart(s, *m_body, m, skin, f.color, 32.0f, 0.3f);
        drawPart(s, *m_fins, m, f.grouper ? FIN : PLAIN, f.color * 0.8f);
        s.setFloat("uBend", 0.0f);
        drawPart(s, *m_jaw, m, skin, f.color * 1.1f, 32.0f, 0.3f);
        if (f.grouper) {
            drawPart(s, *m_mouth, m, PLAIN, { 0.16f, 0.06f, 0.04f });
            drawPart(s, *m_details, m, PLAIN, f.color * 0.5f);
        }

        for (float side : { -1.0f, 1.0f }) {
            mm::mat4 eye = mm::translate(m, { 0.80f, 0.15f, side * 0.18f });
            drawPart(s, *m_sphere, mm::scale(eye, mm::vec3(0.085f)), PLAIN, { 0.95f, 0.75f, 0.25f }, 64.0f, 0.6f);
            eye = mm::translate(eye, { 0.02f, 0.0f, side * 0.062f });
            drawPart(s, *m_sphere, mm::scale(eye, mm::vec3(0.045f)), PLAIN, { 0.02f, 0.02f, 0.02f }, 64.0f, 0.9f);
            mm::mat4 glint = mm::translate(eye, { 0.02f, 0.022f, side * 0.04f });
            drawPart(s, *m_sphere, mm::scale(glint, mm::vec3(0.012f)), PLAIN, { 2.5f, 2.5f, 2.5f });

            mm::mat4 pec = mm::translate(m, { 0.38f, -0.12f, side * 0.25f });
            pec = mm::rotateY(pec, side * (0.45f + 0.3f * std::sin(f.beat * 0.9f)));
            drawPart(s, *m_pectoral, pec, f.grouper ? FIN : PLAIN, f.color * 0.9f);
        }
    }
}
