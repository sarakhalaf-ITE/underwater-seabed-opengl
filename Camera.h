#ifndef CAMERA_H
#define CAMERA_H

#include "Collision.h"

class Camera {
public:
    float x;
    float y;
    float z;

    float lookX;
    float lookY;
    float lookZ;

    float speed;
    int mode;          // 0 = Free Roam, 1 = Orbit, 2 = Driver's Seat
    float orbitAngle;

    float floatTime;

    Camera();

    void moveX(float step, Collision& col);
    void moveZ(float step, Collision& col);
    void lookMouse(int mouseX, int mouseY);
    void apply();
};

#endif#pragma once
