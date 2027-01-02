#pragma once
#include <GL/glew.h>
#include "MiniMath.h"
#include <string>
#include <unordered_map>

// تحميل وترجمة وربط برنامج Shader من ملفين
class Shader {
public:
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const;
    void setInt(const char* name, int v) const;
    void setFloat(const char* name, float v) const;
    void setVec3(const char* name, const mm::vec3& v) const;
    void setVec4Array(const char* name, const float* data, int count) const;
    void setMat4(const char* name, const mm::mat4& m) const;

private:
    GLint loc(const char* name) const;
    GLuint m_id = 0;
    mutable std::unordered_map<std::string, GLint> m_cache;
};
