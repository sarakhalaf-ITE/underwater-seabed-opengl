#ifndef RESTAURANT_INTERIOR_H
#define RESTAURANT_INTERIOR_H

#include <GL/glut.h>
#include "GLTexture.h"

class RestaurantInterior
{
public:
    RestaurantInterior();
    void LoadTextures();
    void Draw();

private:
    GLTexture texWoodFloor;
    GLTexture texKitchenWall;
    GLTexture texGalleyGrub;
    GLTexture texOrderHere;
    GLTexture texWheelTable;
    GLTexture texBarrelWood;

    void DrawTexturedBox(float x, float y, float z, float sx, float sy, float sz,
        GLTexture& tex, float repeatX = 1.0f, float repeatY = 1.0f);
    void DrawTexturedQuad(float x, float y, float z, float width, float height, GLTexture& tex);

    void DrawFloor();
    void DrawBackKitchenWall();
    void DrawCounter();
    void DrawCashRegister();
    void DrawMenuBoard();
    void DrawTables();
    void DrawChairs();
    void DrawDecorations();
    void DrawBarrel(float x, float y, float z, float scale = 1.0f);
    void DrawWheelTable(float x, float z);
    void DrawFishingNet(float x, float y, float z, float width, float height, bool facingRight);
};

#endif