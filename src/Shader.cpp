#include "Shader.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

static GLuint compile(GLenum type, const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open shader: " + path);
    std::stringstream ss;
    ss << file.rdbuf();
    std::string source = ss.str();
    const char* src = source.c_str();

    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        throw std::runtime_error("Compile error in " + path + ":\n" + log);
    }
    return shader;
}

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath) {
    GLuint vs = compile(GL_VERTEX_SHADER, vertexPath);
    GLuint fs = compile(GL_FRAGMENT_SHADER, fragmentPath);
    m_id = glCreateProgram();
    glAttachShader(m_id, vs);
    glAttachShader(m_id, fs);
    glLinkProgram(m_id);
    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint ok = 0;
    glGetProgramiv(m_id, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetProgramInfoLog(m_id, sizeof(log), nullptr, log);
        throw std::runtime_error(std::string("Link error:\n") + log);
    }
}

Shader::~Shader() { glDeleteProgram(m_id); }
void Shader::use() const { glUseProgram(m_id); }
void Shader::setInt(const char* n, int v) const { glUniform1i(loc(n), v); }
void Shader::setFloat(const char* n, float v) const { glUniform1f(loc(n), v); }
void Shader::setVec3(const char* n, const mm::vec3& v) const {
    glUniform3fv(loc(n), 1, mm::value_ptr(v));
}
void Shader::setMat4(const char* n, const mm::mat4& m) const {
    glUniformMatrix4fv(loc(n), 1, GL_FALSE, mm::value_ptr(m));
}
GLint Shader::loc(const char* name) const {
    auto it = m_cache.find(name);
    if (it != m_cache.end()) return it->second;
    return m_cache[name] = glGetUniformLocation(m_id, name);
}
void Shader::setVec4Array(const char* n, const float* data, int count) const { glUniform4fv(loc(n), count, data); }
