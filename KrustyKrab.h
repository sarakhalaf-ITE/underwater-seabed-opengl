#ifndef KRUSTYKRAB_H
#define KRUSTYKRAB_H

#include <GL/glut.h>
#include "GLTexture.h"

class KrustyKrab
{
public:
    KrustyKrab();
    void LoadTextures();
    void Draw();

private:
    GLTexture texWoodExterior;
    GLTexture texKrustySign;
    GLTexture texSandGround;

    void DrawTexturedBox(float x, float y, float z, float sx, float sy, float sz,
        GLTexture& tex, float repeatX = 1.0f, float repeatY = 1.0f);
    void DrawTexturedQuad(float x, float y, float z, float width, float height, GLTexture& tex);

    void DrawGround();
    void DrawExteriorWalls();
    void DrawRoof();
    void DrawEntrance();
    void DrawWindowFrames();
    void DrawRestaurantSign();
    void DrawNauticalFlags();
    void DrawChimney();
    void DrawRoofDetails();
    void DrawEntranceSteps();
};

#endif