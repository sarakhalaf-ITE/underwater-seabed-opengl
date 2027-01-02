#include "Flora.h"
#include <cmath>
#include <random>

namespace {
struct Builder {
    std::vector<Vertex> v;
    std::vector<unsigned int> i;

    // أنبوب مخروطي بين نقطتين
    void tube(mm::vec3 a, mm::vec3 b, float ra, float rb) {
        const int n = 8;
        mm::vec3 axis = mm::normalize(b - a);
        mm::vec3 u = mm::normalize(mm::cross(axis, std::fabs(axis.y) < 0.9f ? mm::vec3(0, 1, 0) : mm::vec3(1, 0, 0)));
        mm::vec3 w = mm::cross(axis, u);
        unsigned int base = static_cast<unsigned int>(v.size());
        for (int k = 0; k <= n; ++k) {
            float t = 6.2831853f * k / n;
            mm::vec3 d = u * std::cos(t) + w * std::sin(t);
            v.push_back({ a + d * ra, d, { float(k) / n, 0 } });
            v.push_back({ b + d * rb, d, { float(k) / n, 1 } });
        }
        for (int k = 0; k < n; ++k) {
            unsigned int q = base + 2 * k;
            i.insert(i.end(), { q, q + 1, q + 2, q + 2, q + 1, q + 3 });
        }
    }

    // تفرع تكراري للمرجان المتشعب
    void branch(mm::vec3 start, mm::vec3 dir, float len, float r, int depth, std::mt19937& rng) {
        std::uniform_real_distribution<float> j(-0.8f, 0.8f);
        mm::vec3 end = start + dir * len;
        tube(start, end, r, r * 0.65f);
        if (depth == 0) { tube(end, end + dir * (r * 0.8f), r * 0.65f, 0.0f); return; }
        for (int k = 0; k < (depth > 1 ? 3 : 2); ++k)
            branch(end, mm::normalize(dir + mm::vec3(j(rng), 0.25f, j(rng))), len * 0.75f, r * 0.65f, depth - 1, rng);
    }

    // ورقة عشب: شريط يضيق نحو الأعلى
    void blade(float x, float z, float h, float lean) {
        const int n = 10;
        unsigned int base = static_cast<unsigned int>(v.size());
        for (int k = 0; k <= n; ++k) {
            float t = float(k) / n;
            float width = 0.11f * (1.0f - t * 0.9f);
            float bend = lean * t * t + 0.07f * std::sin(t * 9.0f);
            v.push_back({ { x + bend - width, h * t, z }, { 0, 0, 1 }, { 0, t } });
            v.push_back({ { x + bend + width, h * t, z }, { 0, 0, 1 }, { 1, t } });
        }
        for (int k = 0; k < n; ++k) {
            unsigned int q = base + 2 * k;
            i.insert(i.end(), { q, q + 1, q + 2, q + 2, q + 1, q + 3 });
        }
    }

    // صدفة صغيرة بأضلاع
    void shell() {
        const int rays = 40, rings = 8;
        unsigned int base = static_cast<unsigned int>(v.size());
        for (int r = 0; r <= rings; ++r)
            for (int k = 0; k <= rays; ++k) {
                float t = float(r) / rings, ang = -1.25f + 2.5f * k / rays;
                float rib = 1.0f + 0.07f * std::fabs(std::sin(k * 0.95f));
                v.push_back({ { std::sin(ang) * t * rib, 0.38f * std::sin(t * 2.6f) * rib, std::cos(ang) * t * rib },
                              { 0, 1, 0 }, { float(k) / rays, t } });
            }
        for (int r = 0; r < rings; ++r)
            for (int k = 0; k < rays; ++k) {
                unsigned int q = base + r * (rays + 1) + k, n = q + rays + 1;
                i.insert(i.end(), { q, n, q + 1, q + 1, n, n + 1 });
            }
    }

    Mesh* build() const { return new Mesh(v, i); }
};
}

Flora::Flora(const std::vector<Obstacle>& rocks, HeightFn height) {
    std::mt19937 rng(2027);
    auto rnd = [&rng](float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng); };

    for (int m = 0; m < 3; ++m) {
        Builder b;
        for (int k = 0; k < 3; ++k)
            b.branch({ 0, 0, 0 }, mm::normalize({ rnd(-0.6f, 0.6f), 1, rnd(-0.6f, 0.6f) }), 0.5f, 0.11f, 3, rng);
        m_meshes.emplace_back(b.build());
    }
    Builder tubes;
    for (int k = 0; k < 9; ++k) {
        mm::vec3 a(rnd(-0.4f, 0.4f), 0, rnd(-0.4f, 0.4f));
        mm::vec3 top = a + mm::vec3(a.x * 0.5f, rnd(0.4f, 1.2f), a.z * 0.5f);
        tubes.tube(a, top, 0.09f, 0.15f);
        tubes.tube(top, top - mm::vec3(0, 0.18f, 0), 0.10f, 0.02f);
    }
    m_meshes.emplace_back(tubes.build());
    m_meshes.emplace_back(Mesh::createRock(40, 56, 0.6f));
    Builder grass;
    for (int k = 0; k < 9; ++k)
        grass.blade(rnd(-0.45f, 0.45f), rnd(-0.45f, 0.45f), rnd(0.8f, 2.2f), rnd(-0.4f, 0.4f));
    m_meshes.emplace_back(grass.build());
    Builder fan;                               // مرجان مروحي مسطح التفرع
    for (int k = -4; k <= 4; ++k) {
        mm::vec3 dir = mm::normalize({ k * 0.2f, 1, 0 });
        mm::vec3 mid = dir * 0.6f;
        fan.tube({ 0, 0, 0 }, mid, 0.05f, 0.03f);
        fan.tube(mid, mid + mm::normalize(dir + mm::vec3(0.35f, 0.2f, 0)) * 0.45f, 0.03f, 0.008f);
        fan.tube(mid, mid + mm::normalize(dir + mm::vec3(-0.35f, 0.2f, 0)) * 0.45f, 0.03f, 0.008f);
    }
    m_meshes.emplace_back(fan.build());
    Builder anemone;
    for (int k = 0; k < 36; ++k) {
        float a = k * 2.4f, r = 0.07f * std::sqrt(float(k));
        mm::vec3 base(std::cos(a) * r, 0, std::sin(a) * r);
        anemone.tube(base, base + mm::vec3(base.x * 0.9f, rnd(0.45f, 0.75f), base.z * 0.9f), 0.05f, 0.025f);
    }
    m_meshes.emplace_back(anemone.build());
    Builder shellShape;
    shellShape.shell();
    m_meshes.emplace_back(shellShape.build());
    m_meshes.emplace_back(Mesh::createRock(10, 14, 0.7f));
    Builder star;
    for (int k = 0; k < 5; ++k) {
        float a = k * 1.2566f;
        star.tube({ 0, 0.08f, 0 }, { std::cos(a), 0.03f, std::sin(a) }, 0.2f, 0.02f);
    }
    m_meshes.emplace_back(star.build());

    const mm::vec3 colors[] = { {0.88f, 0.44f, 0.17f}, {0.70f, 0.17f, 0.15f}, {0.88f, 0.44f, 0.54f},
        {0.86f, 0.70f, 0.24f}, {0.52f, 0.28f, 0.62f}, {0.18f, 0.58f, 0.54f}, {0.86f, 0.54f, 0.43f} };
    auto color = [&]() { return colors[int(rnd(0, 6.99f))]; };
    auto place = [&](int kind, float x, float z, float s, int material, mm::vec3 tint) {
        float lift = kind == BRAIN ? s * 0.35f : kind == PEBBLE ? s * 0.4f : kind == SHELL ? 0.04f : -0.04f;
        mm::vec3 pos(x, height(x, z) + lift, z);
        mm::mat4 model = mm::rotateY(mm::translate(mm::mat4(1.0f), pos), rnd(0, 6.28f));
        float sy = (kind == BRAIN || kind == PEBBLE) ? s * 0.65f : s;
        m_items.push_back({ m_meshes[kind].get(), mm::scale(model, { s, sy, s }), pos, material, tint });
    };
    auto coral = [&](float x, float z) {
        const int kinds[] = { BRANCH_A, BRANCH_B, BRANCH_C, TUBES, BRAIN, FAN };
        int kind = kinds[int(rnd(0, 5.99f))];
        place(kind, x, z, kind == BRAIN ? rnd(0.35f, 0.9f) : rnd(0.55f, 1.5f), CORAL, color());
    };
    auto weed = [&](float x, float z) {
        place(GRASS, x, z, rnd(0.6f, 1.4f), SEAWEED, { rnd(0.08f, 0.22f), rnd(0.38f, 0.60f), rnd(0.18f, 0.32f) });
    };
    auto scatter = [&](int count, float x0, float x1, float z0, float z1, auto&& put) {
        for (int k = 0; k < count; ++k) { float x = rnd(x0, x1), z = rnd(z0, z1); put(x, z); }
    };

    // رقع متجمعة: مراكز عشوائية وحول كل مركز عناصر متقاربة
    auto patches = [&](int count, int each, float x0, float x1, float z0, float z1, float spread, auto&& put) {
        std::normal_distribution<float> offset(0.0f, spread);
        for (int c = 0; c < count; ++c) {
            float cx = rnd(x0, x1), cz = rnd(z0, z1);
            for (int k = 0; k < each; ++k) { float x = cx + offset(rng), z = cz + offset(rng); put(x, z); }
        }
    };

    for (const Obstacle& r : rocks)            // نباتات حول قواعد الصخور
        for (int k = 0; k < 4; ++k) {
            float a = rnd(0, 6.28f), d = rnd(1.15f, 1.7f);
            float x = r.center.x + std::cos(a) * r.radius.x * d, z = r.center.z + std::sin(a) * r.radius.z * d;
            if (r.center.x < -16.0f || k >= 2) weed(x, z); else coral(x, z);
        }
    // قطاع الهامور (الوسط)
    patches(8, 5, -13, 13, -13, 13, 0.9f, [&](float x, float z) { if (x * x + z * z > 30.0f) weed(x, z); });
    // قطاع الشعاب المرجانية (الشرق)
    patches(20, 6, 17, 34, -12, 16, 1.2f, coral);
    scatter(20, 15, 36, -14, 18, coral);
    scatter(18, 15, 34, -14, 18, [&](float x, float z) { place(ANEMONE, x, z, rnd(0.7f, 1.4f), SEAWEED, color()); });
    // قطاع الكهوف (الغرب)
    patches(7, 5, -36, -18, -15, 13, 0.9f, weed);
    // قطاع القاع الرملي (الشمال البعيد)
    patches(7, 5, -18, 18, -38, -18, 0.8f, weed);
    patches(1, 4, 2, 2, -20, -20, 1.4f, coral);      // مرجان ونباتات حول الصخور الصغيرة
    patches(1, 5, 2, 2, -20, -20, 1.5f, weed);
    scatter(70, -20, 20, -38, -16, [&](float x, float z) { place(SHELL, x, z, rnd(0.18f, 0.5f), PLAIN, { 0.95f, rnd(0.65f, 0.9f), rnd(0.55f, 0.8f) }); });
    // حديقة الحي: رقع حول البيوت وخلفها دون إغلاق الطرق والأبواب
    const float plots[][2] = { {-7.6f,25.5f}, {7.6f,25.5f}, {-20,24}, {20,24}, {-8,36}, {8,36}, {-18,37}, {18,38}, {0,40} };
    for (const auto& g : plots) {
        patches(1, 4, g[0], g[0], g[1], g[1], 0.8f, coral);
        patches(1, 3, g[0], g[0], g[1], g[1], 1.0f, weed);
    }
    scatter(40, -20, 20, 16.5f, 19.0f, [&](float x, float z) { place(SHELL, x, z, rnd(0.15f, 0.35f), PLAIN, { 0.95f, rnd(0.7f, 0.9f), rnd(0.6f, 0.8f) }); });
    scatter(10, -20, 20, 22.0f, 24.0f, [&](float x, float z) { if (std::fabs(x) > 2 && std::fabs(std::fabs(x) - 14) > 2) place(STAR, x, z, rnd(0.25f, 0.5f), CORAL, color()); });
    scatter(14, -20, 20, -38, -12, [&](float x, float z) { place(STAR, x, z, rnd(0.3f, 0.65f), CORAL, color()); });
    patches(22, 8, -30, 30, -38, 16, 0.8f, [&](float x, float z) { float g = rnd(0.35f, 0.75f); place(PEBBLE, x, z, rnd(0.06f, 0.2f), PLAIN, { g, g * 0.92f, g * 0.82f }); });
}

void Flora::draw(const Shader& s, const mm::vec3& camera) const {
    for (const Item& it : m_items) {
        if (mm::length(it.position - camera) > 65.0f) continue;   // مخفي بالضباب
        drawPart(s, *it.mesh, it.model, it.material, it.color, 12.0f, 0.1f);
    }
}
