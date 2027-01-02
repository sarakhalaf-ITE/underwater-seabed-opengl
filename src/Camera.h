#pragma once
#include "MiniMath.h"

// كاميرا بوضعين: تجول حر (Free Roam) ودوران حول هدف (Orbit)
class Camera {
public:
    enum class Mode { Free, Orbit, FirstPerson, Seat };

    Camera();
    void setMode(Mode newMode);
    Mode mode() const { return m_mode; }

    // forward/strafe/up قيم من لوحة المفاتيح بين -1 و 1
    void control(float forward, float strafe, float up, float dt, bool fast);
    void rotate(float dx, float dy);   // حركة الفأرة بالبكسل
    void zoom(float steps);            // عجلة الفأرة
    void keepAbove(float groundHeight);
    void walk(float groundHeight, float dt);   // وضع First Person
    void follow(const mm::vec3& seat);         // وضع Driver's Seat
    void look(float yawDegrees);
    void setTarget(const mm::vec3& t, float minDistance) { m_target = t; m_minOrbit = minDistance; }
    void teleport(const mm::vec3& p, float yawDegrees);
    void setPosition(const mm::vec3& p) { m_position = p; }
    void reset();

    mm::vec3 position() const { return m_position; }
    mm::vec3 front() const { return m_front; }
    float fov() const { return m_fov; }
    mm::mat4 viewMatrix() const;

private:
    void update();
    mm::vec3 m_velocity;

    Mode m_mode;
    mm::vec3 m_position, m_front, m_target;
    float m_bob = 0;
    float m_minOrbit = 4.0f;   // أقل مسافة دوران حتى لا تدخل الكاميرا الجدران
    float m_yaw, m_pitch, m_fov, m_distance;
};
