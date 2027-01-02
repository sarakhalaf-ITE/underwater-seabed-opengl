#include "Camera.h"
#include <windows.h>
#include <gl.h>
#include <glu.h>
#include <math.h>

Camera::Camera() {
    x = 0.0f;
    y = 3.0f;
    z = 15.0f;

    lookX = 0.0f;
    lookY = 3.0f;
    lookZ = 5.0f;

    speed = 0.3f;
    mode = 0;
    orbitAngle = 0.0f;

    floatTime = 0.0f;
}

void Camera::moveX(float step, Collision& col) {
    if (mode != 0) {
        return;
    }

    float nextX = x + step;

    if (!col.isColliding(nextX, y, z)) {
        x = nextX;
        col.keepInsideBounds(x, y, z);
    }
}

void Camera::moveZ(float step, Collision& col) {
    if (mode != 0) {
        return;
    }

    float nextZ = z + step;

    if (!col.isColliding(x, y, nextZ)) {
        z = nextZ;
        col.keepInsideBounds(x, y, z);
    }
}

void Camera::lookMouse(int mouseX, int mouseY) {
    if (mode != 0) {
        return;
    }

    lookX = x + (mouseX - 320) * 0.05f;
    lookY = y + (240 - mouseY) * 0.05f;
    lookZ = z - 10.0f;
}

void Camera::apply() {
    if (mode == 0) {
        floatTime += 0.05f;                      
        float bobY = y + sinf(floatTime) * 0.25f;

        gluLookAt(
            x, bobY, z, 
            lookX, lookY, lookZ,
            0.0f, 1.0f, 0.0f
        );
    }
    
    else if (mode == 1) {
        orbitAngle += 0.01f;
        float eyeX = 25.0f * cos(orbitAngle);
        float eyeZ = 25.0f * sin(orbitAngle);

        gluLookAt(
            eyeX, 8.0f, eyeZ,
            0.0f, 2.0f, 0.0f,
            0.0f, 1.0f, 0.0f
        );
    }
    else if (mode == 2) {
    
        gluLookAt(
            x, y, z,
            0.0f, 2.0f, 0.0f,
            0.0f, 1.0f, 0.0f
        );
    }
}