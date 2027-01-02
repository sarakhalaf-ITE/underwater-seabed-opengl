#pragma once
#include <GL/glew.h>
#include "MiniMath.h"
#include "Shader.h"
#include <functional>
#include <vector>

struct Vertex {
    mm::vec3 position;
    mm::vec3 normal;
    mm::vec2 uv;
};

// مجسم ثلاثي الأبعاد (VAO + VBO + EBO) يبنى برمجيا بالكامل
class Mesh {
public:
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices);
    ~Mesh();
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void draw() const;

    static Mesh* createTerrain(float size, int cells, const std::function<float(float, float)>& height);
    static Mesh* createBox();                       // مكعب ضلعه 1
    static Mesh* createRock(int stacks, int slices, float bumpiness = 1.0f); // كرة (مشوهة)

private:
    GLuint m_vao = 0, m_vbo = 0, m_ebo = 0;
    GLsizei m_count = 0;
};

enum Material { TEXTURED = 0, GROUPER = 1, CORAL = 2, BUBBLE = 3, SEAWEED = 4, PLAIN = 5, ROCK = 6, FIN = 7, JELLY = 8, GLASS = 9 };

// رسم جزء واحد بمادة ولون محددين
inline void drawPart(const Shader& s, const Mesh& mesh, const mm::mat4& model, int material,
                     const mm::vec3& color, float shininess = 16.0f, float specular = 0.15f) {
    s.setMat4("uModel", model);
    s.setInt("uMaterial", material);
    s.setVec3("uColor", color);
    s.setFloat("uShininess", shininess);
    s.setFloat("uSpecular", specular);
    mesh.draw();
}
