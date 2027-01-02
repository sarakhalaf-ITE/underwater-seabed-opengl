#include "Hud.h"
#include <windows.h>
#include <GL/glew.h>
#include <cstdio>
#include <cstring>

Hud::Hud() {
    // قائمة عرض لكل حرف من خط Windows
    HDC dc = wglGetCurrentDC();
    HFONT font = CreateFontA(-16, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, ANSI_CHARSET,
                             OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, FIXED_PITCH, "Consolas");
    HGDIOBJ old = SelectObject(dc, font);
    m_font = glGenLists(96);
    wglUseFontBitmapsA(dc, 32, 96, m_font);
    SelectObject(dc, old);
    DeleteObject(font);

    const char* lines[] = {
        "UNDERWATER VILLAGE", "",
        "Mouse: look        Wheel / Z X: zoom",
        "Arrows / WASD: move", "Space / L.Ctrl: up, down    Shift: fast",
        "1 Free  2 Orbit  3 First Person  4 Seat  (C: next)",
        "Tab: capture mouse   Esc: release   Q: quit",
        "M: mute   - =: volume   R: reset   H: hide",
        "E / left click: house door    5: go to village", "",
        "Sectors: Grouper Grounds (center), Coral Reef (east),",
        "Sea Caves (west), Sandy Floor (north)" };
    m_panel = glGenLists(1);
    glNewList(m_panel, GL_COMPILE);
    glColor4f(0.0f, 0.08f, 0.14f, 0.65f);
    glBegin(GL_QUADS);
    glVertex2i(10, 10); glVertex2i(520, 10); glVertex2i(520, 300); glVertex2i(10, 300);
    glEnd();
    glColor4f(0.85f, 0.97f, 1.0f, 1.0f);
    for (int k = 0; k < 12; ++k) text(22, 34 + k * 19, lines[k]);
    glEndList();
}

Hud::~Hud() {
    glDeleteLists(m_panel, 1);
    glDeleteLists(m_font, 96);
}

void Hud::text(int x, int y, const char* line) const {
    glRasterPos2i(x, y);
    glListBase(m_font - 32);
    glCallLists(static_cast<GLsizei>(std::strlen(line)), GL_UNSIGNED_BYTE, line);
}

void Hud::draw(int width, int height, const char* mode, const char* sector, float volume, const char* prompt) const {
    if (!m_visible && !prompt) return;
    glUseProgram(0);
    glBindVertexArray(0);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, height, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (prompt) {                        // تظهر حتى لو كانت القائمة مخفية
        glColor4f(1.0f, 0.95f, 0.4f, 1.0f);
        text(width / 2 - 110, height - 60, prompt);
    }
    if (m_visible) {
    glCallList(m_panel);
    char status[128];
    std::snprintf(status, sizeof(status), "Camera: %s | %s | Sound %d%%", mode, sector, int(volume * 100 + 0.5f));
    glColor4f(1.0f, 0.85f, 0.35f, 1.0f);
    text(22, 278, status);
    }

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}
