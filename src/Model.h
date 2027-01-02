#pragma once
#include "Mesh.h"
#include "Texture.h"
#include <memory>
#include <string>
#include <vector>

// محمل مودلات OBJ + MTL (لون Kd أو خامة map_Kd)
class Model {
public:
    bool load(const std::string& path);
    bool loaded() const { return !m_parts.empty(); }
    // الأجزاء التي يحوي اسم كائنها movingName ترسم بتحويل إضافي (مثل الباب)
    void draw(const Shader& shader, const mm::mat4& transform,
              const std::string& movingName, const mm::mat4& motion) const;
    mm::vec3 low, high;   // حدود المودل

private:
    struct Part { std::unique_ptr<Mesh> mesh; std::shared_ptr<Texture> texture; mm::vec3 color; std::string object; };
    std::vector<Part> m_parts;
};
