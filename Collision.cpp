#include "Collision.h"
#include <math.h>

Collision::Collision() {
    circleCount = 0;
    boxCount = 0;

    minX = -50.0f;
    maxX = 50.0f;
    minZ = -50.0f;
    maxZ = 50.0f;
    minY = 1.0f;
}

void Collision::setBounds(float x1, float x2, float z1, float z2, float yMin) {
    minX = x1;
    maxX = x2;
    minZ = z1;
    maxZ = z2;
    minY = yMin;
}

void Collision::addCircle(float x, float z, float r) {
    if (circleCount < 100) {
        circles[circleCount].centerX = x;
        circles[circleCount].centerZ = z;
        circles[circleCount].radius = r;
        circleCount++;
    }
}

void Collision::addBox(float x1, float x2, float z1, float z2) {
    if (boxCount < 100) {
        boxes[boxCount].minX = x1;
        boxes[boxCount].maxX = x2;
        boxes[boxCount].minZ = z1;
        boxes[boxCount].maxZ = z2;
        boxCount++;
    }
}

bool Collision::isColliding(float x, float y, float z) {
    for (int i = 0; i < circleCount; i++) {
        float dx = x - circles[i].centerX;
        float dz = z - circles[i].centerZ;
        float distance = sqrt(dx * dx + dz * dz);

        if (distance < circles[i].radius) {
            return true;
        }
    }

    for (int i = 0; i < boxCount; i++) {
        bool insideX = (x > boxes[i].minX && x < boxes[i].maxX);
        bool insideZ = (z > boxes[i].minZ && z < boxes[i].maxZ);

        if (insideX && insideZ) {
            return true;
        }
    }

    return false;
}

void Collision::keepInsideBounds(float& x, float& y, float& z) {
    if (x < minX) {
        x = minX;
    }
    if (x > maxX) {
        x = maxX;
    }
    if (z < minZ) {
        z = minZ;
    }
    if (z > maxZ) {
        z = maxZ;
    }
    if (y < minY) {
        y = minY;
    }
}