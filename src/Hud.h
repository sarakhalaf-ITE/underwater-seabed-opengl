#pragma once

// قائمة المعلومات على الشاشة باستخدام OpenGL Display Lists
class Hud {
public:
    Hud();
    ~Hud();
    Hud(const Hud&) = delete;
    Hud& operator=(const Hud&) = delete;
    void toggle() { m_visible = !m_visible; }
    void draw(int width, int height, const char* mode, const char* sector, float volume, const char* prompt) const;

private:
    void text(int x, int y, const char* line) const;
    unsigned int m_font = 0, m_panel = 0;
    bool m_visible = true;
};
