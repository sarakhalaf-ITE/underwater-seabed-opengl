#include "Camera.h"
#include <algorithm>
#include <cmath>

Camera::Camera() { reset(); }

void Camera::reset() {
    m_mode = Mode::Free;
    m_position = mm::vec3(0.0f, 4.0f, 16.0f);
    m_target = mm::vec3(0.0f, 1.0f, 0.0f);
    m_yaw = -90.0f;
    m_pitch = -10.0f;
    m_fov = 60.0f;
    m_distance = 18.0f;
    m_velocity = mm::vec3(0.0f);
    update();
}

void Camera::setMode(Mode newMode) {
    m_mode = newMode;
    m_fov = 60.0f;
    m_velocity = mm::vec3(0.0f);
    if (m_mode == Mode::Orbit) {
        m_distance = mm::clamp(mm::length(m_position - m_target), m_minOrbit, 50.0f);
        mm::vec3 dir = mm::normalize(m_target - m_position);
        m_yaw = mm::degrees(std::atan2(dir.z, dir.x));
        m_pitch = mm::degrees(std::asin(dir.y));
    }
    if (m_mode == Mode::Seat) m_pitch = -8.0f;
    update();
}

void Camera::control(float forward, float strafe, float up, float dt, bool fast) {
    const float k = 1.0f - std::exp(-10.0f * dt); // تنعيم مستقل عن معدل الإطارات
    mm::vec3 ahead(std::cos(mm::radians(m_yaw)), 0.0f, std::sin(mm::radians(m_yaw)));
    mm::vec3 side = mm::cross(ahead, mm::vec3(0, 1, 0));
    mm::vec3 wish = ahead * forward + side * strafe + mm::vec3(0, up, 0);
    if (mm::length(wish) > 0.001f) wish = mm::normalize(wish) * (fast ? 14.0f : 6.0f);
    m_velocity += (wish - m_velocity) * k;

    if (m_mode == Mode::Orbit) {
        // الأسهم: اقتراب/ابتعاد ودوران حول الهدف، Space/Ctrl: ارتفاع الكاميرا
        const float boost = fast ? 2.0f : 1.0f;
        m_distance = mm::clamp(m_distance - forward * 8.0f * boost * dt, m_minOrbit, 50.0f);
        m_yaw -= strafe * 50.0f * boost * dt;
        m_pitch = mm::clamp(m_pitch - up * 35.0f * boost * dt, -89.0f, 89.0f);
    } else if (m_mode != Mode::Seat) {
        m_position += m_velocity * dt;
        m_position.x = mm::clamp(m_position.x, -48.0f, 48.0f);
        m_position.z = mm::clamp(m_position.z, -48.0f, 48.0f);
        m_position.y = std::min(m_position.y, 30.0f);
    }
    update();
}

void Camera::rotate(float dx, float dy) {
    m_yaw += dx * 0.08f;
    m_pitch = mm::clamp(m_pitch + dy * 0.08f, -89.0f, 89.0f);
    update();
}

void Camera::zoom(float steps) {
    if (m_mode == Mode::Orbit)
        m_distance = mm::clamp(m_distance - steps * 1.5f, m_minOrbit, 50.0f);
    else
        m_fov = mm::clamp(m_fov - steps * 3.0f, 25.0f, 75.0f);
    update();
}

void Camera::keepAbove(float groundHeight) {
    // تصادم بسيط: الكاميرا لا تخترق الأرض
    m_position.y = std::max(m_position.y, groundHeight + 0.8f);
}

void Camera::walk(float groundHeight, float dt) {
    // غواص يمشي على القاع مع اهتزاز خفيف للرأس
    const float speed = std::hypot(m_velocity.x, m_velocity.z);
    m_bob += speed * dt * 1.6f;
    m_position.y = groundHeight + 1.7f + 0.07f * std::sin(m_bob) * std::min(speed / 6.0f, 1.0f);
}

void Camera::follow(const mm::vec3& seat) { m_position = seat; }
void Camera::look(float yawDegrees) { m_yaw = yawDegrees; update(); }

void Camera::teleport(const mm::vec3& p, float yawDegrees) {
    m_mode = Mode::FirstPerson;
    m_position = p;
    m_velocity = mm::vec3(0.0f);
    m_yaw = yawDegrees;
    m_pitch = 5.0f;
    update();
}

void Camera::update() {
    float y = mm::radians(m_yaw), p = mm::radians(m_pitch);
    m_front = mm::normalize(mm::vec3(std::cos(y) * std::cos(p), std::sin(p),
                                       std::sin(y) * std::cos(p)));
    if (m_mode == Mode::Orbit)
        m_position = m_target - m_front * m_distance;
}

mm::mat4 Camera::viewMatrix() const {
    return mm::lookAt(m_position, m_position + m_front, mm::vec3(0, 1, 0));
}
