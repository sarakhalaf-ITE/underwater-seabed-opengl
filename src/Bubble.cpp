#include "Bubble.h"
#include <algorithm>
#include <cmath>
#include <random>

static const float SURFACE = 18.0f;   // ارتفاع سطح الماء

Bubbles::Bubbles(HeightFn height) : m_sphere(Mesh::createRock(10, 16, 0.0f)) {
    std::mt19937 rng(11);
    auto rnd = [&rng](float a, float b) { return std::uniform_real_distribution<float>(a, b)(rng); };
    for (int source = 0; source < 18; ++source) {
        float x = rnd(-30, 30), z = rnd(-34, 20);
        for (int k = 0; k < 14; ++k) {
            mm::vec3 o(x + rnd(-0.3f, 0.3f), height(x, z), z + rnd(-0.3f, 0.3f));
            m_bubbles.push_back({ o, rnd(0, SURFACE), rnd(0.7f, 1.6f), rnd(0.03f, 0.11f) });
        }
    }
    // جرس قنديل البحر: نصف كرة
    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    const int rows = 10, cols = 24;
    for (int r = 0; r <= rows; ++r)
        for (int c = 0; c <= cols; ++c) {
            float phi = 1.75f * r / rows, th = 6.2831853f * c / cols;
            mm::vec3 d(std::sin(phi) * std::cos(th), std::cos(phi), std::sin(phi) * std::sin(th));
            v.push_back({ { d.x, d.y * 0.75f, d.z }, d, { 0, 0 } });
        }
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) {
            unsigned int a = r * (cols + 1) + c, b = a + cols + 1;
            idx.insert(idx.end(), { a, b, a + 1, a + 1, b, b + 1 });
        }
    m_bell.reset(new Mesh(v, idx));
    for (int k = 0; k < 9; ++k) m_jellies.push_back({ rnd(-26, 30), rnd(4.5f, 9), rnd(-30, 6) });
}

void Bubbles::update(float dt) {
    m_time += dt;
    for (Bubble& b : m_bubbles) {
        b.y += b.speed * (1.0f + b.y * 0.04f) * dt;           // الطفو: تتسارع أثناء الصعود
        if (b.origin.y + b.y > SURFACE) b.y = 0.0f;
    }
}

void Bubbles::draw(const Shader& s, const mm::vec3& camera) const {
    struct Part { float distance; const Mesh* mesh; mm::mat4 model; int material; mm::vec3 color; float phase; };
    std::vector<Part> parts;
    auto add = [&](const Mesh& mesh, mm::vec3 p, mm::vec3 size, int material, mm::vec3 color, float phase) {
        parts.push_back({ mm::length(p - camera), &mesh, mm::scale(mm::translate(mm::mat4(1.0f), p), size), material, color, phase });
    };
    for (const Bubble& b : m_bubbles)
        add(*m_sphere, b.origin + mm::vec3(0.12f * std::sin(b.y * 3.0f + b.size * 90.0f), b.y, 0),
            mm::vec3(b.size * (1.0f + b.y * 0.02f)), BUBBLE, { 0.6f, 0.85f, 0.95f }, 0);
    for (size_t k = 0; k < m_jellies.size(); ++k) {
        float t = m_time * 0.25f + float(k) * 1.7f;
        mm::vec3 p = m_jellies[k] + mm::vec3(1.5f * std::sin(t), 0.8f * std::sin(t * 2.3f), 1.5f * std::cos(t * 0.8f));
        mm::vec3 color = k % 2 ? mm::vec3(0.9f, 0.45f, 0.8f) : mm::vec3(0.5f, 0.6f, 1.0f);
        add(*m_bell, p, mm::vec3(0.6f), JELLY, color, float(k));
        for (int a = 0; a < 7; ++a)                              // لوامس من حبات متتالية
            for (int j = 1; j <= 6; ++j)
                add(*m_sphere, p + mm::vec3(0.35f * std::cos(a * 0.9f) + 0.07f * std::sin(m_time * 2.0f - j), -0.19f * j,
                                            0.35f * std::sin(a * 0.9f)), { 0.03f, 0.11f, 0.03f }, JELLY, color, 0);
    }
    std::sort(parts.begin(), parts.end(), [](const Part& a, const Part& b) { return a.distance > b.distance; });

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    for (const Part& p : parts) {
        s.setFloat("uPhase", p.phase);
        drawPart(s, *p.mesh, p.model, p.material, p.color, 96.0f, 0.8f);
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}
