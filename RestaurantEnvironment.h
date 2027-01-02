#ifndef RESTAURANT_ENVIRONMENT_H
#define RESTAURANT_ENVIRONMENT_H

#include <GL/glut.h>

class RestaurantEnvironment
{
public:
    RestaurantEnvironment();
    void Draw();

private:
    void DrawRoadAndPathway();
    void DrawOutdoorSeating();
    void DrawUmbrellaTable(float x, float z, float r, float g, float b);
    void DrawRopeFence();
    void DrawFencePost(float x, float z);
    void DrawRocksAndCorals();
    void DrawCoralCluster(float x, float z, float scale, float r, float g, float b);
    void DrawSeaweed(float x, float z, float height);
    void DrawStarfish(float x, float z, float r, float g, float b);
};

#endif#pragma once
