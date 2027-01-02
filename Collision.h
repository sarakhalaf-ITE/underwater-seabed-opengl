#ifndef COLLISION_H
#define COLLISION_H

class CircleObstacle {
public:
    float centerX;
    float centerZ;
    float radius;
};

class BoxObstacle {
public:
    float minX, maxX;
    float minZ, maxZ;
};

class Collision {
public:
    CircleObstacle circles[100];
    int circleCount;

    BoxObstacle boxes[100];
    int boxCount;

    float minX, maxX;
    float minZ, maxZ;
    float minY;

    Collision();

    void setBounds(float x1, float x2, float z1, float z2, float yMin);
    void addCircle(float x, float z, float r);
    void addBox(float x1, float x2, float z1, float z2);

    bool isColliding(float x, float y, float z);
    void keepInsideBounds(float& x, float& y, float& z);
};

#endif