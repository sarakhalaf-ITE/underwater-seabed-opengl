#include "Mesh.h"
#include <cmath>
#include <cstddef>

Mesh::Mesh(const std::vector<Vertex>& v, const std::vector<unsigned int>& i)
    : m_count(static_cast<GLsizei>(i.size())) {
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(Vertex), v.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, i.size() * sizeof(unsigned int), i.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
    glBindVertexArray(0);
}

Mesh::~Mesh() {
    glDeleteVertexArrays(1, &m_vao);
    glDeleteBuffers(1, &m_vbo);
    glDeleteBuffers(1, &m_ebo);
}

void Mesh::draw() const {
    glBindVertexArray(m_vao);
    glDrawElements(GL_TRIANGLES, m_count, GL_UNSIGNED_INT, nullptr);
}

// ربط شبكة من النقاط بمثلثات
static void gridIndices(std::vector<unsigned int>& idx, int rows, int cols) {
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) {
            unsigned int a = r * (cols + 1) + c, b = a + cols + 1;
            idx.insert(idx.end(), { a, b, a + 1, a + 1, b, b + 1 });
        }
}

Mesh* Mesh::createTerrain(float size, int cells, const std::function<float(float, float)>& height) {
    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    const float step = size / cells, e = 0.1f;
    for (int r = 0; r <= cells; ++r)
        for (int c = 0; c <= cells; ++c) {
            float x = -size / 2 + c * step, z = -size / 2 + r * step;
            // الناظم من ميل التضاريس
            mm::vec3 n(height(x - e, z) - height(x + e, z), 2 * e,
                        height(x, z - e) - height(x, z + e));
            v.push_back({ { x, height(x, z), z }, mm::normalize(n), { x * 0.2f, z * 0.2f } });
        }
    gridIndices(idx, cells, cells);
    return new Mesh(v, idx);
}

Mesh* Mesh::createBox() {
    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    const mm::vec3 normals[6] = { {1,0,0}, {-1,0,0}, {0,1,0}, {0,-1,0}, {0,0,1}, {0,0,-1} };
    for (const mm::vec3& n : normals) {
        mm::vec3 up = std::abs(n.y) > 0.5f ? mm::vec3(0, 0, 1) : mm::vec3(0, 1, 0);
        mm::vec3 right = mm::cross(up, n);
        unsigned int base = static_cast<unsigned int>(v.size());
        const mm::vec2 uv[4] = { {0,0}, {1,0}, {1,1}, {0,1} };
        for (const mm::vec2& t : uv)
            v.push_back({ (n + right * (t.x * 2 - 1) + up * (t.y * 2 - 1)) * 0.5f, n, t });
        idx.insert(idx.end(), { base, base + 1, base + 2, base, base + 2, base + 3 });
    }
    return new Mesh(v, idx);
}

Mesh* Mesh::createRock(int stacks, int slices, float bumpiness) {
    const float PI = 3.14159265f;
    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    for (int i = 0; i <= stacks; ++i)
        for (int j = 0; j <= slices; ++j) {
            float phi = PI * i / stacks, th = 2 * PI * j / slices;
            mm::vec3 d(std::sin(phi) * std::cos(th), std::cos(phi), std::sin(phi) * std::sin(th));
            float bump = 1.0f + bumpiness * (0.18f * std::sin(5 * d.x + 2 * d.y) * std::cos(4 * d.z)
                              + 0.08f * std::sin(9 * d.y + 7 * d.z));
            v.push_back({ d * bump, d, { 2.0f * j / slices, 1.0f * i / stacks } });
        }
    // حساب النواظم بعد التشويه لتظهر التعرجات في الإضاءة
    gridIndices(idx, stacks, slices);
    std::vector<mm::vec3> acc(v.size(), mm::vec3(0));
    for (size_t k = 0; k < idx.size(); k += 3) {
        unsigned int a = idx[k], b = idx[k + 1], c = idx[k + 2];
        mm::vec3 n = mm::cross(v[b].position - v[a].position, v[c].position - v[a].position);
        if (mm::dot(n, v[a].position + v[b].position + v[c].position) < 0) n = -n;
        acc[a] += n; acc[b] += n; acc[c] += n;
    }
    for (size_t k = 0; k < v.size(); ++k)
        if (mm::length(acc[k]) > 1e-6f) v[k].normal = mm::normalize(acc[k]);
    return new Mesh(v, idx);
}
