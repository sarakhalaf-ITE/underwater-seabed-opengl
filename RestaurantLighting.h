#ifndef RESTAURANT_LIGHTING_H
#define RESTAURANT_LIGHTING_H

#include <GL/glut.h>

class RestaurantLighting
{
public:
    bool interiorLightOn;
    bool doorLightsOn;    

    RestaurantLighting();
    void Setup();
    void UpdateLights();
    void DrawLamp(float x, float y, float z);
    void DrawHangingLamp(float x, float y, float z);
    void DrawExteriorLights();
    void DrawInteriorLights();
};

#endif