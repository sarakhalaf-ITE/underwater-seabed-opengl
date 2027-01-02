#include "House.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <iostream>

namespace {
const float PI = 3.14159265f;
const float CX = 0.0f, CZ = 31.0f, R = 6.0f;        // بيت الصدفة
const float TX = -14.0f, TZ = 29.0f;                // المنارة
const float MX = 14.0f, MZ = 29.0f;                 // بيت المودل
const float UP = 3.6f, TOP = 7.0f;
const int SEG = 64;
const float MIRROR_X = 1.5f, MIRROR_Z = CZ + 4.2f;   // مرآة غرفة النوم

// سطح برمجي عام: f(u,v) تعطي النقطة و keep تحدد الخلايا المرسومة
Mesh* surface(int nu, int nv, const std::function<mm::vec3(float, float)>& f,
              const std::function<bool(int, int)>& keep = nullptr) {
    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    for (int j = 0; j < nv; ++j)
        for (int i = 0; i < nu; ++i) {
            if (keep && !keep(i, j)) continue;
            unsigned int base = static_cast<unsigned int>(v.size());
            for (int c = 0; c < 4; ++c) {
                float u = float(i + (c & 1)) / nu, w = float(j + c / 2) / nv;
                mm::vec3 p = f(u, w);
                mm::vec3 n = mm::cross(f(u + 0.002f, w) - p, f(u, w + 0.002f) - p);
                n = mm::length(n) > 1e-9f ? mm::normalize(n) : mm::vec3(0, 1, 0);
                mm::vec3 d = f(u, w);
                v.push_back({ d, n, { u * 10.0f, w * 3.0f } });
            }
            idx.insert(idx.end(), { base, base + 1, base + 2, base + 2, base + 1, base + 3 });
        }
    return new Mesh(v, idx);
}
// نقطة على دائرة: الزاوية صفر هي الواجهة (باتجاه -z)
mm::vec3 ring(float cx, float cz, float r, float u, float y) {
    float a = u * 2 * PI - PI;
    return { cx + r * std::sin(a), y, cz - r * std::cos(a) };
}
bool doorCell(int i, float y) { return std::abs(2 * i + 1 - SEG) < 4 && y < 2.9f; }
bool windowCell(int i, float y) {
    const int at[] = { 23, 24, 39, 40, 15, 16, 47, 48, 0, 63 };
    bool column = std::find(std::begin(at), std::end(at), i) != std::end(at);
    return column && ((y > 1.2f && y < 2.6f) || (y > 4.6f && y < 5.8f));
}
const float BANDS[] = { 0.0f, 1.2f, 2.6f, 2.9f, UP, 4.6f, 5.8f, TOP };

void pushCircle(mm::vec3& p, float cx, float cz, float r) {
    float dx = p.x - cx, dz = p.z - cz, d = std::hypot(dx, dz);
    if (d < r && d > 1e-4f) { p.x = cx + dx * r / d; p.z = cz + dz * r / d; }
}
}

Village::Village()
    : m_cube(Mesh::createBox()), m_wood(new Texture("Textures/wood.png")),
      m_plaster(new Texture("Textures/plaster.png")), m_brick(new Texture("Textures/brick.png")),
      m_sand(new Texture("Textures/sand.png")) {
    buildShellHouse();
    buildLighthouse();

    const mm::mat4 one(1.0f);
    const float half = R * std::sin(4 * PI / SEG), z = CZ - R * std::cos(4 * PI / SEG) - 0.05f;
    m_doors.push_back({ { CX, 0.0f, z }, mm::translate(one, { CX - half, 0.02f, z }),
                        2 * half, 2.88f, 0.16f, 1.75f, { 0.30f, 0.95f, 0.85f }, false, 0.0f });
    m_doors.push_back({ { TX, 0.0f, TZ - 3.1f }, mm::translate(one, { TX - 0.8f, 0.0f, TZ - 3.14f }),
                        1.6f, 2.4f, 0.1f, 1.75f, { 0.55f, 0.38f, 0.25f }, false, 0.0f });

    // طرق رملية تربط البيوت
    const mm::vec3 road(0.80f, 0.68f, 0.55f);
    auto path = [&](float x, float z, float w, float d) { box({ x, 0.02f, z }, { w, 0.04f, d }, road, false, false, false); };
    path(0, 20.5f, 31, 2.4f);
    path(0, 23.3f, 2.4f, 3.4f);
    path(TX, 23.6f, 1.8f, 4.0f);
    path(MX, 23.0f, 1.8f, 2.8f);

    // البيت الثالث: مودل جاهز من ملف
    // المودل الجاهز house.obj له الأولوية، وإلا يحمل البديل
    // البيت الثالث: مودل جاهز فقط
    if (m_model.load("Models/house.obj")) {
        const mm::vec3 size = m_model.high - m_model.low;
        const float k = 1.5f * std::min(5.5f / std::max(size.y, 0.001f), 8.0f / std::max(std::max(size.x, size.z), 0.001f));
        const mm::vec3 mid = (m_model.high + m_model.low) * 0.5f;
        mm::mat4 t = mm::rotateY(mm::translate(mm::mat4(1.0f), { MX, 0.0f, MZ }), PI);
        m_modelTransform = mm::translate(mm::scale(t, mm::vec3(k)), { -mid.x, -m_model.low.y, -mid.z });
        m_modelRadius = std::max(size.x, size.z) * k * 0.49f;
        // الباب الدائري (كائن hatch في المودل) يدور حول حافته اليسرى
        Door hatch{ { MX, 0.0f, MZ - 2.0f * k }, mm::mat4(1.0f), 0, 0, 0, -1.9f, {}, false, 0.0f };
        hatch.inModel = true;
        m_doors.push_back(hatch);
    } else {
        std::cerr << "Models/house.obj not found: the third plot stays empty (see Models/README.txt)\n";
    }
}

void Village::box(mm::vec3 c, mm::vec3 size, mm::vec3 color, bool wood, bool solid, bool indoor) {
    m_boxes.push_back({ c, size, color, wood, solid, indoor });
}

void Village::buildShellHouse() {
    auto add = [&](std::vector<Shape>& list, Mesh* mesh, const Texture* t, mm::vec3 color, int material, bool indoor) {
        list.push_back({ std::unique_ptr<Mesh>(mesh), t, color, material, indoor });
    };
    // جداران (خارجي وداخلي) بفتحات حقيقية للباب والنوافذ
    for (int band = 0; band < 7; ++band) {
        const float y0 = BANDS[band], y1 = BANDS[band + 1], mid = (y0 + y1) / 2;
        auto solid = [mid](int i, int) { return !doorCell(i, mid) && !windowCell(i, mid); };
        auto wall = [=](float r) { return [=](float u, float v) { return ring(CX, CZ, r, u, y0 + (y1 - y0) * v); }; };
        add(m_shapes, surface(SEG, 1, wall(R), solid), m_plaster.get(), { 1.22f, 0.78f, 0.62f }, TEXTURED, false);
        add(m_shapes, surface(SEG, 1, wall(R - 0.3f), solid), m_plaster.get(), { 0.72f, 0.90f, 0.92f }, TEXTURED, true);
        add(m_glass, surface(SEG, 1, wall(R - 0.15f), [mid](int i, int) { return windowCell(i, mid); }),
            nullptr, { 0.6f, 0.85f, 1.0f }, GLASS, false);
    }
    // إطارات بارزة حول الجدار
    for (float y : { 0.15f, 2.98f, UP + 0.15f, TOP })
        add(m_shapes, surface(SEG, 6, [y](float u, float v) {
                float a = v * 2 * PI;
                return ring(CX, CZ, R + 0.16f * std::cos(a), u, y + 0.16f * std::sin(a)); },
            [y](int i, int) { return !doorCell(i, y); }), nullptr, { 0.95f, 0.90f, 0.78f }, PLAIN, false);
    // سقف على شكل صدفة حلزونية
    add(m_shapes, surface(96, 48, [](float u, float v) {
            float whorl = std::fabs(std::sin((v * 4.0f + u) * PI));
            float r = (R + 0.35f) * std::pow(1.0f - v, 0.85f) * (0.86f + 0.22f * whorl);
            return ring(CX + 1.2f * v * v, CZ, r, u, TOP + 5.5f * v); }),
        m_plaster.get(), { 1.15f, 0.50f, 0.72f }, TEXTURED, false);
    add(m_shapes, surface(SEG, 8, [](float u, float v) { return ring(CX, CZ, (R - 0.3f) * v, u, TOP - 0.05f); }),
        m_plaster.get(), { 0.9f, 0.9f, 0.95f }, TEXTURED, true);
    // الأرضيتان مع فتحة الدرج في الطابق العلوي
    const float r = R - 0.3f;
    auto slab = [r](float y) { return [r, y](float u, float v) { return mm::vec3(CX - r + 2 * r * u, y, CZ - r + 2 * r * v); }; };
    const int n = 60;
    auto inside = [r, n](int i, int j, float& x, float& z) {
        x = -r + 2 * r * (i + 0.5f) / n; z = -r + 2 * r * (j + 0.5f) / n;
        return std::hypot(x, z) < r + 0.05f;
    };
    add(m_shapes, surface(n, n, slab(0.06f), [inside](int i, int j) { float x, z; return inside(i, j, x, z); }),
        m_wood.get(), { 1.0f, 0.95f, 0.9f }, TEXTURED, true);
    add(m_shapes, surface(n, n, slab(UP), [inside](int i, int j) {
            float x, z; return inside(i, j, x, z) && !(x > 2.35f && x < 4.05f && std::fabs(z) < 2.4f); }),
        m_wood.get(), { 0.85f, 0.75f, 0.7f }, TEXTURED, true);

    // ---- الأثاث: الإحداثيات نسبة إلى مركز البيت ----
    auto f = [&](float x, float y, float z, float w, float h, float d, mm::vec3 c, bool wood, bool solid = true) {
        box({ CX + x, y, CZ + z }, { w, h, d }, c, wood, solid);
    };
    const mm::vec3 white(0.93f, 0.95f, 0.97f), dark(0.12f, 0.13f, 0.16f), oak(0.85f, 0.65f, 0.45f),
        teal(0.15f, 0.55f, 0.58f), coral(0.90f, 0.42f, 0.35f), yellow(0.95f, 0.78f, 0.30f), steel(0.65f, 0.70f, 0.75f);
    // غرفة المعيشة: أريكة، طاولة، تلفاز، سجاد، رف كتب
    f(-2.7f, .08f, 1.5f, 3.4f, .03f, 3.2f, coral, false, false);
    f(-2.7f, .35f, -.1f, 2.6f, .5f, .9f, teal, false);
    f(-2.7f, .85f, -.48f, 2.6f, .6f, .25f, teal, false);
    for (float s : { -1.0f, 1.0f }) f(-2.7f + s * 1.35f, .55f, -.1f, .25f, .75f, .95f, teal * 0.8f, false);
    f(-3.3f, .75f, -.2f, .55f, .35f, .2f, yellow, false, false);
    f(-2.7f, .55f, 1.5f, 1.3f, .1f, .8f, oak, true);
    for (float sx : { -.55f, .55f }) for (float sz : { -.3f, .3f }) f(-2.7f + sx, .28f, 1.5f + sz, .1f, .5f, .1f, oak, true, false);
    f(-2.5f, .68f, 1.5f, .18f, .16f, .18f, white, false, false);
    f(-2.7f, .4f, 3.5f, 1.8f, .7f, .6f, oak, true);
    f(-2.7f, 1.3f, 3.55f, 1.6f, 1.0f, .12f, dark, false);
    f(-2.7f, 1.3f, 3.48f, 1.42f, .84f, .02f, { 0.25f, 0.65f, 0.95f }, false, false);
    f(-5.0f, 1.5f, .8f, .35f, .08f, 1.6f, oak, true, false);
    for (int k = 0; k < 6; ++k) f(-5.0f, 1.75f, .2f + k * .22f, .25f, .42f, .14f, k % 2 ? coral : yellow, false, false);
    // المطبخ: خزائن، مجلى، فرن، ثلاجة، أدوات
    f(.4f, .5f, 4.6f, 2.8f, .95f, .8f, yellow, true);
    f(.4f, 1.0f, 4.6f, 2.9f, .08f, .9f, steel, false);
    f(.4f, 2.3f, 4.9f, 2.6f, .8f, .45f, yellow, true, false);
    for (float s : { -.6f, .1f, .8f, 1.5f }) f(s, .55f, 4.18f, .06f, .25f, .05f, dark, false, false);
    f(-.3f, 1.05f, 4.55f, .7f, .04f, .5f, dark, false, false);
    f(-.3f, 1.25f, 4.8f, .07f, .35f, .07f, steel, false, false);
    for (float sx : { .85f, 1.4f }) for (float sz : { 4.4f, 4.75f }) f(sx, 1.06f, sz, .3f, .04f, .22f, dark, false, false);
    f(.85f, 1.2f, 4.4f, .35f, .24f, .35f, coral, false, false);
    f(1.1f, .5f, 4.18f, .7f, .5f, .04f, dark, false, false);
    f(2.7f, 1.15f, 3.9f, .95f, 2.2f, .85f, white, false);
    f(2.35f, 1.5f, 3.45f, .06f, .6f, .06f, steel, false, false);
    f(2.7f, 1.6f, 3.47f, .93f, .03f, .02f, dark, false, false);
    // الدرج والدرابزين
    for (int k = 0; k < 12; ++k) {
        float h = UP * (k + 1) / 12.0f;
        f(3.2f, h - .15f, -2.4f + .4f * k + .2f, 1.6f, .3f, .4f, oak, true, false);
        f(2.33f, h + .45f, -2.4f + .4f * k + .2f, .07f, .9f, .07f, white, false, false);
    }
    f(2.33f, UP + .9f, .4f, .1f, .1f, 4.0f, coral, true, false);
    // الطابق العلوي: سرير، خزانة، طاولة جانبية، مصباح
    f(-3.0f, UP + .35f, 1.2f, 1.8f, .45f, 2.8f, oak, true);
    f(-3.0f, UP + .68f, 1.0f, 1.7f, .22f, 2.3f, teal, false, false);
    f(-3.0f, UP + .8f, 2.25f, 1.2f, .2f, .5f, white, false, false);
    f(-3.0f, UP + .9f, 2.65f, 1.9f, 1.2f, .14f, oak, true, false);
    f(-1.6f, UP + .35f, 2.3f, .6f, .7f, .6f, oak, true);
    f(-1.6f, UP + .95f, 2.3f, .1f, .5f, .1f, steel, false, false);
    f(-1.6f, UP + 1.3f, 2.3f, .45f, .3f, .45f, yellow, false, false);
    f(0.0f, UP + 1.2f, 4.7f, 1.8f, 2.4f, .7f, coral, true);
    f(0.0f, UP + 1.2f, 4.33f, .04f, 2.2f, .02f, dark, false, false);
    f(-1.2f, UP + .02f, -1.5f, 2.4f, .03f, 1.8f, yellow, false, false);
    // لوحات على الجدار
    f(-4.9f, 2.1f, -1.9f, .1f, .8f, 1.0f, oak, true, false);
    f(-4.83f, 2.1f, -1.9f, .02f, .6f, .8f, teal, false, false);
    // إطار المرآة وظهرها
    for (float s : { -0.75f, 0.75f }) f(1.5f + s, UP + 1.3f, 4.2f, .1f, 2.3f, .12f, oak, true);
    f(1.5f, UP + 2.45f, 4.2f, 1.6f, .1f, .12f, oak, true, false);
    f(1.5f, UP + .18f, 4.2f, 1.6f, .1f, .12f, oak, true, false);
    f(1.5f, UP + 1.3f, 4.32f, 1.5f, 2.3f, .06f, dark, true);
    // حواجز تصادم غير مرئية حول فتحة الدرج
    auto block = [&](float x, float y, float z, float w, float h, float d) {
        m_blocks.push_back({ { CX + x, y, CZ + z }, { w, h, d }, {}, false, true, true });
    };
    block(2.29f, 2.3f, .15f, .12f, 4.6f, 3.5f);     // جانب الدرج
    block(4.07f, UP + .6f, 0.0f, .1f, 1.2f, 4.8f);
    block(3.2f, UP + .6f, -2.45f, 1.7f, 1.2f, .1f);
    block(3.2f, 1.3f, 2.45f, 1.7f, 2.6f, .1f);
}

void Village::buildLighthouse() {
    auto add = [&](Mesh* mesh, const Texture* t, mm::vec3 color, int material, std::vector<Shape>& list) {
        list.push_back({ std::unique_ptr<Mesh>(mesh), t, color, material, false });
    };
    auto tube = [](float r0, float r1, float y0, float y1) {
        return surface(48, 6, [=](float u, float v) { return ring(TX, TZ, r0 + (r1 - r0) * v, u, y0 + (y1 - y0) * v); });
    };
    add(tube(3.0f, 2.1f, 0.0f, 8.0f), m_brick.get(), { 0.62f, 0.90f, 1.08f }, TEXTURED, m_shapes);
    add(tube(2.8f, 2.8f, 8.0f, 8.4f), m_brick.get(), { 0.9f, 0.85f, 0.75f }, TEXTURED, m_shapes);
    add(tube(0.0f, 2.8f, 8.4f, 8.41f), m_brick.get(), { 0.9f, 0.85f, 0.75f }, TEXTURED, m_shapes);
    add(tube(1.6f, 1.6f, 8.4f, 10.0f), nullptr, { 1.0f, 0.9f, 0.55f }, GLASS, m_glass);
    add(tube(2.2f, 0.0f, 10.0f, 12.0f), m_brick.get(), { 0.85f, 0.38f, 0.30f }, TEXTURED, m_shapes);
    for (int k = 0; k < 8; ++k) {
        float a = k * PI / 4;
        box({ TX + 1.6f * std::sin(a), 9.2f, TZ + 1.6f * std::cos(a) }, { .14f, 1.6f, .14f }, { .25f, .3f, .35f }, false, false, false);
    }
    box({ TX, 1.2f, TZ - 2.9f }, { 1.6f, 2.4f, .4f }, { 0.08f, 0.09f, 0.12f }, false, false, false);
    box({ TX + .5f, 1.2f, TZ - 3.13f }, { .01f, .01f, .01f }, { 0.05f, 0.06f, 0.08f }, false, false, false);
    for (float y : { 4.2f, 6.4f }) {
        float z = TZ - (3.0f - 0.9f * y / 8.0f);
        box({ TX, y, z }, { 1.1f, 1.1f, .3f }, { 0.92f, 0.86f, 0.74f }, true, false, false);
        box({ TX, y, z - .17f }, { .8f, .8f, .06f }, { 0.15f, 0.35f, 0.5f }, false, false, false);
    }
}

void Village::update(float dt) {
    for (Door& d : m_doors)
        d.amount = mm::clamp(d.amount + (d.open ? dt : -dt) * 1.4f, 0.0f, 1.0f);
}

int Village::nearestDoor(const mm::vec3& p) const {
    // لا تفاعل من الطابق العلوي أو من ارتفاع كبير
    if (p.y > 6.5f || (insideHouse(p) && p.y > UP)) return -1;
    int best = -1;
    float distance = 5.5f;
    for (size_t k = 0; k < m_doors.size(); ++k) {
        const float d = std::hypot(p.x - m_doors[k].position.x, p.z - m_doors[k].position.z);
        if (d < distance) { distance = d; best = static_cast<int>(k); }
    }
    // أي مكان حول واجهة بيت الصدفة يكفي للتفاعل مع بابه الرئيسي
    const float shell = std::hypot(p.x - m_doors[0].position.x, p.z - m_doors[0].position.z);
    if (shell < 7.5f || (best < 0 && std::hypot(p.x - CX, p.z - CZ) < R + 4.0f)) return 0;
    return best;
}

bool Village::toggleDoor(const mm::vec3& p) {
    const int k = nearestDoor(p);
    if (k < 0) return false;
    Door& d = m_doors[k];
    // لا يغلق باب بيت الصدفة على لاعب واقف في المدخل
    if (k == 0 && d.open && std::fabs(p.x - CX) < 1.3f && std::fabs(p.z - d.position.z) < 0.9f) return false;
    d.open = !d.open;
    return true;
}

const char* Village::doorPrompt(const mm::vec3& p) const {
    const int k = nearestDoor(p);
    if (k < 0) return nullptr;
    return m_doors[k].open ? "Press E to close the door" : "Press E to open the door";
}

float Village::floorAt(const mm::vec3& eye) const {
    const float x = eye.x - CX, z = eye.z - CZ, feet = eye.y - 1.7f;
    if (std::hypot(x, z) > R) return 0.0f;
    if (x > 2.35f && x < 4.05f && std::fabs(z) <= 2.4f) {
        const float ramp = UP * (z + 2.4f) / 4.8f;
        if (std::fabs(feet - ramp) < 1.3f) return ramp;
    }
    return feet > 2.3f ? UP : 0.06f;
}

void Village::collide(mm::vec3& p, const mm::vec3& previous) const {
    // جدار بيت الصدفة: يحدد الجانب من الموضع السابق
    const float d = std::hypot(p.x - CX, p.z - CZ);
    const bool wasInside = std::hypot(previous.x - CX, previous.z - CZ) < R - 0.15f && previous.y < TOP;
    const bool atDoor = m_doors[0].amount > 0.8f && std::fabs(p.x - CX) < 1.05f && std::fabs(p.z - (CZ - R)) < 1.2f;
    if (atDoor && p.y < 4.5f) p.y = std::min(p.y, 2.5f);   // Free Roam: ينخفض ليعبر من المدخل
    const bool doorway = m_doors[0].amount > 0.8f && std::fabs(p.x - CX) < 1.05f && p.z < CZ && p.y < 2.7f;
    if (wasInside) {
        if (!doorway && d > R - 0.65f) { p.x = CX + (p.x - CX) * (R - 0.65f) / d; p.z = CZ + (p.z - CZ) * (R - 0.65f) / d; }
        p.y = std::min(p.y, TOP - 0.3f);
        const bool stairs = p.x - CX > 2.35f && p.x - CX < 4.05f && std::fabs(p.z - CZ) < 2.5f;
        if (!stairs) p.y = previous.y > UP ? std::max(p.y, UP + 0.3f) : std::min(p.y, UP - 0.25f);
    } else if (!doorway) {
        const float roof = p.y < TOP ? R : R * std::max(0.0f, 1.0f - (p.y - TOP) / 5.5f);
        if (p.y < TOP + 5.5f) pushCircle(p, CX, CZ, roof + 0.45f);
    }
    if (p.y < 12.0f) pushCircle(p, TX, TZ, 3.4f);
    if (p.y < 7.0f && m_modelRadius > 0.0f) pushCircle(p, MX, MZ, m_modelRadius + 0.25f);

    // صناديق الأثاث والحواجز: دفع أفقي من أقرب جهة
    auto push = [&p](const Box& b) {
        if (!b.solid) return;
        const float hx = b.size.x / 2 + 0.25f, hz = b.size.z / 2 + 0.25f, hy = b.size.y / 2;
        const float dx = p.x - b.center.x, dz = p.z - b.center.z;
        if (std::fabs(dx) >= hx || std::fabs(dz) >= hz || p.y > b.center.y + hy + 0.9f || p.y < b.center.y - hy - 0.2f) return;
        if (hx - std::fabs(dx) < hz - std::fabs(dz)) p.x = b.center.x + (dx < 0 ? -hx : hx);
        else p.z = b.center.z + (dz < 0 ? -hz : hz);
    };
    for (const Box& b : m_boxes) push(b);
    for (const Box& b : m_blocks) push(b);
}

bool Village::insideHouse(const mm::vec3& p) {
    return std::hypot(p.x - CX, p.z - CZ) <= R;
}

mm::vec3 Village::nearestHouse(const mm::vec3& p) {
    const mm::vec3 houses[] = { { CX, 3, CZ }, { TX, 4, TZ }, { MX, 2, MZ } };
    mm::vec3 best = houses[0];
    for (const mm::vec3& h : houses)
        if (mm::length(h - p) < mm::length(best - p)) best = h;
    return best;
}

void Village::draw(const Shader& s) const {
    const mm::mat4 one(1.0f);
    for (const Shape& sh : m_shapes) {
        if (sh.texture) sh.texture->bind(0);
        s.setInt("uIndoor", sh.indoor);
        drawPart(s, *sh.mesh, one, sh.material, sh.color, 12.0f, 0.06f);
    }
    for (const Box& b : m_boxes) {
        (b.wood ? *m_wood : b.indoor ? *m_plaster : *m_sand).bind(0);
        s.setInt("uIndoor", b.indoor);
        drawPart(s, *m_cube, mm::scale(mm::translate(one, b.center), b.size), TEXTURED, b.color, 24.0f, 0.1f);
    }
    // كل باب يدور حول مفصلته
    s.setInt("uIndoor", 0);
    m_wood->bind(0);
    for (const Door& d : m_doors) {
        if (d.inModel) continue;
        mm::mat4 hinge = mm::rotateY(d.hinge, d.amount * d.swing);
        drawPart(s, *m_cube, mm::scale(mm::translate(hinge, { d.width / 2, d.height / 2, 0 }), { d.width, d.height, d.thickness }),
                 TEXTURED, d.color, 32.0f, 0.2f);
        for (float side : { -1.0f, 1.0f })
            drawPart(s, *m_cube, mm::scale(mm::translate(hinge, { d.width - 0.25f, d.height / 2, side * d.thickness * 0.8f }), mm::vec3(0.13f)),
                     PLAIN, { 1.0f, 0.82f, 0.3f }, 96.0f, 0.8f);
    }
    if (m_model.loaded()) {
        // مفصلة الباب الدائري بإحداثيات المودل
        const mm::vec3 pivot(-0.51f, 1.48f, 2.0f);
        const float angle = m_doors.size() > 2 ? m_doors[2].amount * m_doors[2].swing : 0.0f;
        const mm::mat4 motion = mm::translate(mm::rotateY(mm::translate(mm::mat4(1.0f), pivot), angle), -pivot);
        m_model.draw(s, m_modelTransform, "_hatch", motion);
    }
    s.setInt("uIndoor", 0);
}

void Village::drawMirror(const Shader& s, const mm::vec3& camera) const {
    if (!insideHouse(camera) || camera.y < UP || camera.z >= MIRROR_Z) return;
    const mm::mat4 one(1.0f);
    const mm::mat4 pane = mm::scale(mm::translate(one, { CX + MIRROR_X, UP + 1.31f, MIRROR_Z }), { 1.4f, 2.18f, 0.02f });
    s.setInt("uIndoor", 1);

    // 1) تعليم بكسلات المرآة الظاهرة في Stencil
    glEnable(GL_STENCIL_TEST);
    glStencilMask(0xFF);
    glClear(GL_STENCIL_BUFFER_BIT);
    glStencilFunc(GL_ALWAYS, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
    glDepthMask(GL_FALSE);
    drawPart(s, *m_cube, pane, PLAIN, mm::vec3(0.0f));

    // 2) تصفير العمق داخل المرآة فقط
    glStencilFunc(GL_EQUAL, 1, 0xFF);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_ALWAYS);
    glDepthRange(1.0, 1.0);
    drawPart(s, *m_cube, pane, PLAIN, mm::vec3(0.0f));
    glDepthRange(0.0, 1.0);
    glDepthFunc(GL_LESS);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    // 3) رسم الغرفة معكوسة حول مستوى المرآة (دون ظهر المرآة نفسه)
    const mm::mat4 reflect = mm::scale(mm::translate(one, { 0.0f, 0.0f, 2.0f * MIRROR_Z }), { 1.0f, 1.0f, -1.0f });
    s.setFloat("uClipZ", MIRROR_Z);          // إهمال ما يقع خلف المرآة
    s.setInt("uMirror", 1);
    for (const Shape& sh : m_shapes) {
        if (!sh.indoor) continue;
        if (sh.texture) sh.texture->bind(0);
        drawPart(s, *sh.mesh, reflect, sh.material, sh.color, 12.0f, 0.06f);
    }
    for (const Box& b : m_boxes) {
        if (!b.indoor) continue;
        (b.wood ? *m_wood : *m_plaster).bind(0);
        drawPart(s, *m_cube, mm::scale(mm::translate(reflect, b.center), b.size), TEXTURED, b.color, 24.0f, 0.1f);
    }

    s.setInt("uMirror", 0);

    // 4) طبقة زجاج خفيفة تعيد كتابة العمق على سطح المرآة
    glDepthFunc(GL_ALWAYS);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    drawPart(s, *m_cube, pane, GLASS, { 0.7f, 0.85f, 0.95f }, 96.0f, 0.6f);
    glDisable(GL_BLEND);
    glDepthFunc(GL_LESS);
    glDisable(GL_STENCIL_TEST);
    s.setInt("uIndoor", 0);
}

void Village::drawGlass(const Shader& s) const {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    for (const Shape& sh : m_glass)
        drawPart(s, *sh.mesh, mm::mat4(1.0f), sh.material, sh.color, 96.0f, 0.6f);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}
