#pragma once
#include <GL/glew.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include "Audio.h"
#include "Camera.h"
#include "Hud.h"
#include "Environment.h"
#include "Lighting.h"
#include "Shader.h"
#include <memory>

// النافذة وحلقة الرسم ومعالجة الإدخال
class Application {
public:
    Application();
    ~Application();
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;
    void run();

private:
    void processInput(float dt);
    void render(float time);
    void onKey(int key);
    void onMouse(double x, double y);

    GLFWwindow* m_window = nullptr;
    void setMode(Camera::Mode mode);
    void useDoor();
    Camera m_camera;
    Audio m_audio;
    std::unique_ptr<Hud> m_hud;
    Lighting m_lighting;
    std::unique_ptr<Shader> m_sceneShader, m_backShader, m_raysShader;
    std::unique_ptr<Environment> m_environment;
    GLuint m_emptyVao = 0;
    double m_lastX = 0, m_lastY = 0;
    bool m_firstMouse = true, m_captured = true, m_wireframe = false;
};
