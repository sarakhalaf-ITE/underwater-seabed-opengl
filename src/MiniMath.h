#pragma once
// مكتبة رياضيات صغيرة للمشروع (بديل عن GLM). المصفوفات column-major كما يتوقعها OpenGL.
#include <cmath>
#include <utility>

namespace mm {

struct vec2 {
    float x, y;
    vec2(float a = 0, float b = 0) : x(a), y(b) {}
};

struct vec3 {
    float x, y, z;
    vec3(float s = 0) : x(s), y(s), z(s) {}
    vec3(float a, float b, float c) : x(a), y(b), z(c) {}
    vec3 operator-() const { return { -x, -y, -z }; }
    vec3& operator+=(const vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
};

inline vec3 operator+(vec3 a, const vec3& b) { return a += b; }
inline vec3 operator-(const vec3& a, const vec3& b) { return { a.x - b.x, a.y - b.y, a.z - b.z }; }
inline vec3 operator*(const vec3& a, float s) { return { a.x * s, a.y * s, a.z * s }; }

inline float dot(const vec3& a, const vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float length(const vec3& v) { return std::sqrt(dot(v, v)); }
inline vec3 normalize(const vec3& v) { return v * (1.0f / length(v)); }
inline vec3 cross(const vec3& a, const vec3& b) {
    return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
}

inline float radians(float deg) { return deg * 3.14159265358979f / 180.0f; }
inline float degrees(float rad) { return rad * 180.0f / 3.14159265358979f; }
inline float clamp(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

// العنصر في العمود c والصف r هو m[c * 4 + r]
struct mat4 {
    float m[16];
    explicit mat4(float diagonal = 1.0f) : m{} { m[0] = m[5] = m[10] = m[15] = diagonal; }
};

inline mat4 operator*(const mat4& a, const mat4& b) {
    mat4 out(0.0f);
    for (int c = 0; c < 4; ++c)
        for (int r = 0; r < 4; ++r)
            for (int k = 0; k < 4; ++k)
                out.m[c * 4 + r] += a.m[k * 4 + r] * b.m[c * 4 + k];
    return out;
}

// إبقاء الدوران وحذف الإزاحة
inline mat4 rotationOnly(mat4 a) {
    a.m[12] = a.m[13] = a.m[14] = 0.0f;
    a.m[3] = a.m[7] = a.m[11] = 0.0f;
    a.m[15] = 1.0f;
    return a;
}

inline mat4 translate(const mat4& a, const vec3& v) {
    mat4 t;
    t.m[12] = v.x; t.m[13] = v.y; t.m[14] = v.z;
    return a * t;
}

inline mat4 scale(const mat4& a, const vec3& v) {
    mat4 s;
    s.m[0] = v.x; s.m[5] = v.y; s.m[10] = v.z;
    return a * s;
}

inline mat4 rotateY(const mat4& a, float r) {
    mat4 m;
    m.m[0] = m.m[10] = std::cos(r); m.m[8] = std::sin(r); m.m[2] = -std::sin(r);
    return a * m;
}
inline mat4 rotateX(const mat4& a, float r) {
    mat4 m;
    m.m[5] = m.m[10] = std::cos(r); m.m[6] = std::sin(r); m.m[9] = -std::sin(r);
    return a * m;
}
inline mat4 rotateZ(const mat4& a, float r) {
    mat4 m;
    m.m[0] = m.m[5] = std::cos(r); m.m[1] = std::sin(r); m.m[4] = -std::sin(r);
    return a * m;
}

inline mat4 perspective(float fovy, float aspect, float zNear, float zFar) {
    const float t = std::tan(fovy / 2.0f);
    mat4 p(0.0f);
    p.m[0] = 1.0f / (aspect * t);
    p.m[5] = 1.0f / t;
    p.m[10] = -(zFar + zNear) / (zFar - zNear);
    p.m[11] = -1.0f;
    p.m[14] = -(2.0f * zFar * zNear) / (zFar - zNear);
    return p;
}

inline mat4 lookAt(const vec3& eye, const vec3& center, const vec3& up) {
    const vec3 f = normalize(center - eye);
    const vec3 s = normalize(cross(f, up));
    const vec3 u = cross(s, f);
    mat4 v;
    v.m[0] = s.x;  v.m[4] = s.y;  v.m[8] = s.z;
    v.m[1] = u.x;  v.m[5] = u.y;  v.m[9] = u.z;
    v.m[2] = -f.x; v.m[6] = -f.y; v.m[10] = -f.z;
    v.m[12] = -dot(s, eye);
    v.m[13] = -dot(u, eye);
    v.m[14] = dot(f, eye);
    return v;
}

// معكوس المصفوفة بطريقة Gauss-Jordan مع اختيار المحور الأكبر
inline mat4 inverse(const mat4& src) {
    double a[4][8] = {};
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) a[r][c] = src.m[c * 4 + r];
        a[r][4 + r] = 1.0;
    }
    for (int col = 0; col < 4; ++col) {
        int pivot = col;
        for (int r = col + 1; r < 4; ++r)
            if (std::fabs(a[r][col]) > std::fabs(a[pivot][col])) pivot = r;
        if (a[pivot][col] == 0.0) return mat4(); // لا معكوس
        for (int c = 0; c < 8; ++c) std::swap(a[col][c], a[pivot][c]);
        const double d = a[col][col];
        for (int c = 0; c < 8; ++c) a[col][c] /= d;
        for (int r = 0; r < 4; ++r) {
            if (r == col) continue;
            const double factor = a[r][col];
            for (int c = 0; c < 8; ++c) a[r][c] -= factor * a[col][c];
        }
    }
    mat4 out;
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c) out.m[c * 4 + r] = static_cast<float>(a[r][4 + c]);
    return out;
}

inline const float* value_ptr(const vec3& v) { return &v.x; }
inline const float* value_ptr(const mat4& a) { return a.m; }

} // namespace mm
