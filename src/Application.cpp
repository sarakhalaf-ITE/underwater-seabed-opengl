#include "Application.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

static Application* self(GLFWwindow* w) {
    return static_cast<Application*>(glfwGetWindowUserPointer(w));
}

Application::Application() {
    if (!glfwInit()) throw std::runtime_error("GLFW init failed");
    // Compatibility profile: يسمح باستخدام Display Lists لاحقا (متطلب إضافي)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);

    m_window = glfwCreateWindow(1280, 720, "Underwater Village - Phase 2.5 [build 6]", nullptr, nullptr);
    if (!m_window) throw std::runtime_error("Window creation failed (OpenGL 3.3 required)");
    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
        throw std::runtime_error("GLEW init failed");
    std::cout << "OpenGL " << glGetString(GL_VERSION) << "\n";

    glfwSetWindowUserPointer(m_window, this);
    glfwSetKeyCallback(m_window, [](GLFWwindow* w, int key, int, int action, int) {
        if (action == GLFW_PRESS) self(w)->onKey(key);
    });
    glfwSetCursorPosCallback(m_window, [](GLFWwindow* w, double x, double y) { self(w)->onMouse(x, y); });
    glfwSetMouseButtonCallback(m_window, [](GLFWwindow* w, int button, int action, int) {
        if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS && self(w)->m_captured) self(w)->useDoor();
    });
    glfwSetScrollCallback(m_window, [](GLFWwindow* w, double, double dy) {
        self(w)->m_camera.zoom(static_cast<float>(dy));
    });
    glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    m_hud.reset(new Hud());
    m_audio.start();
    glGenVertexArrays(1, &m_emptyVao);

    m_sceneShader.reset(new Shader("Shaders/scene.vert", "Shaders/scene.frag"));
    m_backShader.reset(new Shader("Shaders/background.vert", "Shaders/background.frag"));
    m_environment.reset(new Environment());
    m_raysShader.reset(new Shader("Shaders/background.vert", "Shaders/rays.frag"));
}

Application::~Application() {
    // تحرير موارد OpenGL قبل إغلاق السياق
    m_environment.reset();
    m_hud.reset();
    m_sceneShader.reset();
    m_backShader.reset();
    m_raysShader.reset();
    glDeleteVertexArrays(1, &m_emptyVao);
    glfwDestroyWindow(m_window);
    glfwTerminate();
}

void Application::onKey(int key) {
    switch (key) {
    case GLFW_KEY_ESCAPE:   // يحرر الفأرة فقط ولا يغلق البرنامج
        m_captured = false;
        glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        break;
    case GLFW_KEY_Q: glfwSetWindowShouldClose(m_window, 1); break;
    case GLFW_KEY_1: setMode(Camera::Mode::Free); break;
    case GLFW_KEY_2: setMode(Camera::Mode::Orbit); break;
    case GLFW_KEY_3: setMode(Camera::Mode::FirstPerson); break;
    case GLFW_KEY_4: setMode(Camera::Mode::Seat); break;
    case GLFW_KEY_C: setMode(static_cast<Camera::Mode>((static_cast<int>(m_camera.mode()) + 1) % 4)); break;
    case GLFW_KEY_E: useDoor(); break;
    case GLFW_KEY_5: m_camera.teleport({ 0.0f, 1.7f, 19.0f }, 90.0f); break;
    case GLFW_KEY_H: m_hud->toggle(); break;
    case GLFW_KEY_M: m_audio.toggleMute(); break;
    case GLFW_KEY_MINUS: m_audio.changeVolume(-0.1f); break;
    case GLFW_KEY_EQUAL: m_audio.changeVolume(0.1f); break;
    case GLFW_KEY_R: m_camera.reset(); break;
    case GLFW_KEY_F1:
        m_wireframe = !m_wireframe;
        break;
    case GLFW_KEY_TAB:
        m_captured = !m_captured;
        m_firstMouse = true; // لمنع قفزة الكاميرا عند إعادة الالتقاط
        glfwSetInputMode(m_window, GLFW_CURSOR, m_captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
        break;
    }
}

void Application::useDoor() {
    const mm::vec3 p = m_camera.position();
    const bool done = m_environment->village().toggleDoor(p);
    // سطر تشخيص يظهر في نافذة Console
    std::cout << "Door key at (" << p.x << ", " << p.y << ", " << p.z << "): "
              << (done ? "toggled" : "no door in range") << std::endl;
}

void Application::setMode(Camera::Mode mode) {
    if (mode == Camera::Mode::Orbit) {
        const mm::vec3 p = m_camera.position();
        if (p.z > 14.0f) m_camera.setTarget(Village::nearestHouse(p), 10.0f);
        else m_camera.setTarget({ 0.0f, 1.0f, 0.0f }, 4.0f);
    }
    m_camera.setMode(mode);
    if (mode == Camera::Mode::Seat) m_camera.look(m_environment->heroYaw());
}

void Application::onMouse(double x, double y) {
    if (!m_captured) return;
    if (!m_firstMouse)
        m_camera.rotate(static_cast<float>(x - m_lastX), static_cast<float>(m_lastY - y));
    m_firstMouse = false;
    m_lastX = x;
    m_lastY = y;
}

void Application::processInput(float dt) {
    auto down = [this](int k) { return glfwGetKey(m_window, k) == GLFW_PRESS ? 1.0f : 0.0f; };
    const bool fast = down(GLFW_KEY_LEFT_SHIFT) + down(GLFW_KEY_RIGHT_SHIFT) > 0;
    const mm::vec3 previous = m_camera.position();
    m_camera.control(down(GLFW_KEY_UP) + down(GLFW_KEY_W) - down(GLFW_KEY_DOWN) - down(GLFW_KEY_S),
                     down(GLFW_KEY_RIGHT) + down(GLFW_KEY_D) - down(GLFW_KEY_LEFT) - down(GLFW_KEY_A),
                     down(GLFW_KEY_SPACE) - down(GLFW_KEY_LEFT_CONTROL), dt, fast);
    m_camera.zoom((down(GLFW_KEY_Z) - down(GLFW_KEY_X)) * 10.0f * dt);
    m_environment->update(dt);
    m_environment->update(dt);

    if (m_camera.mode() == Camera::Mode::Seat) {
        m_camera.follow(m_environment->heroSeat());
    } else {
        // التصادم مع الصخور والكهوف ثم مع الأرض
        mm::vec3 p = m_camera.position();
        for (const Obstacle& o : m_environment->colliders()) pushOut(p, o, 0.45f);
        if (m_camera.mode() != Camera::Mode::Orbit) m_environment->village().collide(p, previous);
        m_camera.setPosition(p);
        const float ground = Village::insideHouse(p) ? m_environment->village().floorAt(p)
                                                     : Environment::heightAt(p.x, p.z);
        if (m_camera.mode() == Camera::Mode::FirstPerson) m_camera.walk(ground, dt);
        else m_camera.keepAbove(ground);
    }
    m_audio.update(m_camera.position());
}

void Application::render(float time) {
    int w, h;
    glfwGetFramebufferSize(m_window, &w, &h);
    if (w == 0 || h == 0) return; // النافذة مصغرة
    glViewport(0, 0, w, h);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    mm::mat4 proj = mm::perspective(mm::radians(m_camera.fov()), float(w) / h, 0.1f, 200.0f);
    mm::mat4 view = m_camera.viewMatrix();

    // خلفية بتدرج لوني مائي
    glDisable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    m_backShader->use();
    m_backShader->setMat4("uInvViewProj", mm::inverse(proj * mm::rotationOnly(view)));
    glBindVertexArray(m_emptyVao);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    glEnable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, m_wireframe ? GL_LINE : GL_FILL);
    m_sceneShader->use();
    m_sceneShader->setMat4("uViewProj", proj * view);
    m_lighting.apply(*m_sceneShader, m_camera.position(), time);
    m_environment->draw(*m_sceneShader, m_camera.position());

    // أشعة الشمس: طبقة إضافية ناعمة (Additive Blending)
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    m_raysShader->use();
    m_raysShader->setMat4("uInvViewProj", mm::inverse(proj * mm::rotationOnly(view)));
    m_raysShader->setFloat("uTime", time);
    glBindVertexArray(m_emptyVao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);

    const char* modes[] = { "Free Roam", "Orbit", "First Person", "Driver's Seat (grouper)" };
    m_hud->draw(w, h, modes[static_cast<int>(m_camera.mode())],
                Environment::sectorName(m_camera.position()), m_audio.volume(),
                m_environment->village().doorPrompt(m_camera.position()));
}

void Application::run() {
    double last = glfwGetTime();
    while (!glfwWindowShouldClose(m_window)) {
        double now = glfwGetTime();
        float dt = std::min(static_cast<float>(now - last), 0.05f);
        last = now;
        glfwPollEvents();
        processInput(dt);
        render(static_cast<float>(now));
        glfwSwapBuffers(m_window);
    }
}
