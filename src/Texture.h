#pragma once
#include <GL/glew.h>
#include <string>

// خامة ثنائية الأبعاد محملة بواسطة stb_image
class Texture {
public:
    explicit Texture(const std::string& path);
    ~Texture();
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    void bind(int unit = 0) const;

private:
    GLuint m_id = 0;
};
