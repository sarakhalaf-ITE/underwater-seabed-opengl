#ifndef RESTAURANT_MATERIALS_H
#define RESTAURANT_MATERIALS_H

#include <GL/glut.h>

class RestaurantMaterials
{
public:
    void SetupWood();
    void SetupDarkWood();
    void SetupMetal();
    void SetupRedFabric();
    void SetupFloorWood();
    void SetupGlass();
    void EndGlass();
    void DrawGlass(float x, float y, float z, float width, float height, float rotY = 0.0f);
};

#endif