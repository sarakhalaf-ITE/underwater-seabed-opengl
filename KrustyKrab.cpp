#include "KrustyKrab.h"
#include <math.h>

KrustyKrab::KrustyKrab()
{
    texWoodExterior.texture[0] = 0;
    texKrustySign.texture[0] = 0;
    texSandGround.texture[0] = 0;
}

void KrustyKrab::LoadTextures()
{
    texWoodExterior.Load((char*)"textures/dark wood.bmp");
    texKrustySign.Load((char*)"textures/krusty krab.bmp");
    texSandGround.Load((char*)"textures/sand.bmp");
}
static void DrawBox(float x, float y, float z, float sx, float sy, float sz, float r, float g, float b)
{
    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void KrustyKrab::DrawTexturedBox(float x, float y, float z, float sx, float sy, float sz,
    GLTexture& tex, float repeatX, float repeatY)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);

    if (tex.texture[0] != 0)
    {
        tex.Use();
        glColor3f(1.0f, 1.0f, 1.0f);
    }

    glBegin(GL_QUADS);
  
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f);       glVertex3f(-0.5f, -0.5f, 0.5f);
    glTexCoord2f(repeatX, 0.0f);    glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(repeatX, repeatY); glVertex3f(0.5f, 0.5f, 0.5f);
    glTexCoord2f(0.0f, repeatY);    glVertex3f(-0.5f, 0.5f, 0.5f);
   
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f);       glVertex3f(0.5f, -0.5f, -0.5f);
    glTexCoord2f(repeatX, 0.0f);    glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(repeatX, repeatY); glVertex3f(-0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, repeatY);    glVertex3f(0.5f, 0.5f, -0.5f);
    
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f);       glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(repeatX, 0.0f);    glVertex3f(-0.5f, -0.5f, 0.5f);
    glTexCoord2f(repeatX, repeatY); glVertex3f(-0.5f, 0.5f, 0.5f);
    glTexCoord2f(0.0f, repeatY);    glVertex3f(-0.5f, 0.5f, -0.5f);
    
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f);       glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(repeatX, 0.0f);    glVertex3f(0.5f, -0.5f, -0.5f);
    glTexCoord2f(repeatX, repeatY); glVertex3f(0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, repeatY);    glVertex3f(0.5f, 0.5f, 0.5f);
    
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f);       glVertex3f(-0.5f, 0.5f, 0.5f);
    glTexCoord2f(repeatX, 0.0f);    glVertex3f(0.5f, 0.5f, 0.5f);
    glTexCoord2f(repeatX, repeatY); glVertex3f(0.5f, 0.5f, -0.5f);
    glTexCoord2f(0.0f, repeatY);    glVertex3f(-0.5f, 0.5f, -0.5f);
    
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f);       glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(repeatX, 0.0f);    glVertex3f(0.5f, -0.5f, -0.5f);
    glTexCoord2f(repeatX, repeatY); glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(0.0f, repeatY);    glVertex3f(-0.5f, -0.5f, 0.5f);
    glEnd();

    if (tex.texture[0] != 0) glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void KrustyKrab::DrawTexturedQuad(float x, float y, float z, float width, float height, GLTexture& tex)
{
    glPushMatrix();
    glTranslatef(x, y, z);

    if (tex.texture[0] != 0)
    {
        tex.Use();
        glColor3f(1.0f, 1.0f, 1.0f);
    }

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-width * 0.5f, -height * 0.5f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(width * 0.5f, -height * 0.5f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(width * 0.5f, height * 0.5f, 0.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-width * 0.5f, height * 0.5f, 0.0f);
    glEnd();

    if (tex.texture[0] != 0) glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void KrustyKrab::Draw()
{
    glPushMatrix();
    DrawGround();
    DrawExteriorWalls();
    DrawRoof();
    DrawEntrance();
    DrawWindowFrames();
    DrawNauticalFlags();
    DrawRestaurantSign();
    DrawChimney();
    DrawRoofDetails();
    DrawEntranceSteps();
    glPopMatrix();
}

void KrustyKrab::DrawGround()
{
    glPushMatrix();
    if (texSandGround.texture[0] != 0)
    {
        texSandGround.Use();
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    else
    {
        glColor3f(0.82f, 0.78f, 0.56f);
    }

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-45.0f, -0.08f, 45.0f);
    glTexCoord2f(8.0f, 0.0f); glVertex3f(45.0f, -0.08f, 45.0f);
    glTexCoord2f(8.0f, 8.0f); glVertex3f(45.0f, -0.08f, -45.0f);
    glTexCoord2f(0.0f, 8.0f); glVertex3f(-45.0f, -0.08f, -45.0f);
    glEnd();

    if (texSandGround.texture[0] != 0) glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}

void KrustyKrab::DrawExteriorWalls()
{
   
    DrawTexturedBox(0.0f, 3.0f, -6.0f, 22.0f, 6.0f, 0.5f, texWoodExterior, 4.0f, 1.5f);

  
    DrawTexturedBox(-11.0f, 1.0f, 0.0f, 0.5f, 2.0f, 12.0f, texWoodExterior, 2.5f, 0.5f);
    DrawTexturedBox(-11.0f, 5.2f, 0.0f, 0.5f, 1.6f, 12.0f, texWoodExterior, 2.5f, 0.5f);
    DrawTexturedBox(-11.0f, 3.2f, -4.5f, 0.5f, 2.4f, 3.0f, texWoodExterior, 1.0f, 1.0f);
    DrawTexturedBox(-11.0f, 3.2f, 4.5f, 0.5f, 2.4f, 3.0f, texWoodExterior, 1.0f, 1.0f);

  
    DrawTexturedBox(11.0f, 1.0f, 0.0f, 0.5f, 2.0f, 12.0f, texWoodExterior, 2.5f, 0.5f);
    DrawTexturedBox(11.0f, 5.2f, 0.0f, 0.5f, 1.6f, 12.0f, texWoodExterior, 2.5f, 0.5f);
    DrawTexturedBox(11.0f, 3.2f, -4.5f, 0.5f, 2.4f, 3.0f, texWoodExterior, 1.0f, 1.0f);
    DrawTexturedBox(11.0f, 3.2f, 4.5f, 0.5f, 2.4f, 3.0f, texWoodExterior, 1.0f, 1.0f);

    
    DrawTexturedBox(-6.4f, 0.75f, 6.0f, 9.2f, 1.5f, 0.5f, texWoodExterior, 2.0f, 0.5f);
    DrawTexturedBox(6.4f, 0.75f, 6.0f, 9.2f, 1.5f, 0.5f, texWoodExterior, 2.0f, 0.5f);

    DrawTexturedBox(-10.2f, 3.0f, 6.0f, 1.6f, 3.0f, 0.5f, texWoodExterior, 0.5f, 1.0f);
    DrawTexturedBox(-2.8f, 3.0f, 6.0f, 2.0f, 3.0f, 0.5f, texWoodExterior, 0.5f, 1.0f);
    DrawTexturedBox(2.8f, 3.0f, 6.0f, 2.0f, 3.0f, 0.5f, texWoodExterior, 0.5f, 1.0f);
    DrawTexturedBox(10.2f, 3.0f, 6.0f, 1.6f, 3.0f, 0.5f, texWoodExterior, 0.5f, 1.0f);

    DrawTexturedBox(0.0f, 5.2f, 6.0f, 22.0f, 1.6f, 0.5f, texWoodExterior, 4.0f, 0.5f);
}

void KrustyKrab::DrawRoof()
{
    const int segments = 20;
    const float radius = 6.5f;
    const float halfLen = 11.4f;
    const float baseY = 5.5f;

    if (texWoodExterior.texture[0] != 0)
    {
        texWoodExterior.Use();
        glColor3f(0.85f, 0.75f, 0.65f);
    }
    else
    {
        glColor3f(0.48f, 0.24f, 0.10f);
    }

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; i++)
    {
        float t = (float)i / segments;
        float angle = t * 3.14159265f;
        float z = cosf(angle) * radius;
        float y = baseY + sinf(angle) * 4.2f;
        glNormal3f(0.0f, sinf(angle), cosf(angle));
        glTexCoord2f(0.0f, t * 3.0f); glVertex3f(-halfLen, y, z);
        glTexCoord2f(4.0f, t * 3.0f); glVertex3f(halfLen, y, z);
    }
    glEnd();

    if (texWoodExterior.texture[0] != 0) glDisable(GL_TEXTURE_2D);

    for (float x = -11.0f; x <= 11.1f; x += 5.5f)
    {
        for (int i = 0; i < segments; i++)
        {
            float a1 = (float)i / segments * 3.14159265f;
            float a2 = (float)(i + 1) / segments * 3.14159265f;
            float zMid = (cosf(a1) + cosf(a2)) * 0.5f * (radius + 0.15f);
            float yMid = baseY + (sinf(a1) + sinf(a2)) * 0.5f * 4.25f;
            DrawBox(x, yMid, zMid, 0.35f, 0.35f, 1.0f, 0.32f, 0.15f, 0.06f);
        }
    }

    glColor3f(0.52f, 0.30f, 0.13f);
    for (int side = -1; side <= 1; side += 2)
    {
        float x = side * halfLen;
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f((float)side, 0.0f, 0.0f);
        glVertex3f(x, baseY, 0.0f);
        for (int i = 0; i <= segments; i++)
        {
            float angle = (float)i / segments * 3.14159265f;
            glVertex3f(x, baseY + sinf(angle) * 4.2f, cosf(angle) * radius);
        }
        glEnd();
    }
}

void KrustyKrab::DrawEntrance()
{
    DrawBox(-2.0f, 2.2f, 6.2f, 0.45f, 4.4f, 0.6f, 0.30f, 0.15f, 0.05f);
    DrawBox(2.0f, 2.2f, 6.2f, 0.45f, 4.4f, 0.6f, 0.30f, 0.15f, 0.05f);
    DrawBox(0.0f, 4.4f, 6.2f, 4.45f, 0.45f, 0.6f, 0.30f, 0.15f, 0.05f);
}

void KrustyKrab::DrawWindowFrames()
{
    float winX[2] = { -6.6f, 6.6f };
    for (int i = 0; i < 2; i++)
    {
        DrawBox(winX[i], 4.5f, 6.25f, 5.8f, 0.25f, 0.25f, 0.28f, 0.14f, 0.05f);
        DrawBox(winX[i], 1.5f, 6.25f, 5.8f, 0.25f, 0.25f, 0.28f, 0.14f, 0.05f);
        DrawBox(winX[i] - 2.8f, 3.0f, 6.25f, 0.25f, 3.0f, 0.25f, 0.28f, 0.14f, 0.05f);
        DrawBox(winX[i] + 2.8f, 3.0f, 6.25f, 0.25f, 3.0f, 0.25f, 0.28f, 0.14f, 0.05f);
    }

    for (int side = -1; side <= 1; side += 2)
    {
        float x = side * 11.28f;
        glColor3f(0.32f, 0.18f, 0.08f);
        glLineWidth(3.0f);
        glBegin(GL_LINES);
        for (float offset = -2.5f; offset <= 2.5f; offset += 1.2f)
        {
            glVertex3f(x, 2.0f, offset - 1.2f);
            glVertex3f(x, 4.4f, offset + 1.2f);
            glVertex3f(x, 4.4f, offset - 1.2f);
            glVertex3f(x, 2.0f, offset + 1.2f);
        }
        glEnd();
        glLineWidth(1.0f);
    }
}

void KrustyKrab::DrawNauticalFlags()
{
    glColor3f(0.9f, 0.85f, 0.7f);
    glLineWidth(3.0f);
    glBegin(GL_LINE_STRIP);
    for (int i = -10; i <= 10; i++)
    {
        float x = i * 0.9f;
        float y = 5.6f - (1.0f - (i * i) / 100.0f) * 1.1f;
        glVertex3f(x, y, 6.6f);
    }
    glEnd();
    glLineWidth(1.0f);

    float fx[5] = { -6.5f, -3.3f, 0.0f, 3.3f, 6.5f };
    float colors[5][3] = {
        { 0.9f, 0.2f, 0.2f },
        { 0.95f, 0.85f, 0.15f },
        { 0.2f, 0.45f, 0.9f },
        { 0.95f, 0.95f, 0.95f },
        { 0.15f, 0.65f, 0.35f }
    };

    for (int i = 0; i < 5; i++)
    {
        float y = 4.9f - (1.0f - (fx[i] * fx[i]) / 81.0f) * 0.5f;
        DrawBox(fx[i], y - 0.5f, 6.62f, 1.1f, 0.9f, 0.06f, colors[i][0], colors[i][1], colors[i][2]);
    }
}

void KrustyKrab::DrawRestaurantSign()
{
    glPushMatrix();
    glTranslatef(-14.5f, 0.0f, 5.5f);

    DrawBox(0.0f, 5.5f, 0.0f, 0.45f, 11.0f, 0.45f, 0.68f, 0.45f, 0.22f);

    glColor3f(0.92f, 0.72f, 0.82f);
    glPushMatrix();
    glTranslatef(0.0f, 11.5f, -0.1f);
    glScalef(2.9f, 2.3f, 0.5f);
    glutSolidSphere(1.0f, 20, 16);
    glPopMatrix();

    if (texKrustySign.texture[0] != 0)
        DrawTexturedQuad(0.0f, 11.5f, 0.45f, 4.8f, 3.6f, texKrustySign);
    else
        DrawBox(0.0f, 11.5f, 0.45f, 3.2f, 1.2f, 0.15f, 0.85f, 0.18f, 0.18f);

    glPopMatrix();
}

void KrustyKrab::DrawChimney()
{
    glPushMatrix();
    glTranslatef(-2.0f, 10.2f, -1.0f);
    glColor3f(0.45f, 0.58f, 0.68f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    GLUquadric* quad = gluNewQuadric();
    gluCylinder(quad, 0.85f, 0.95f, 2.0f, 16, 4);
    gluDeleteQuadric(quad);
    glPopMatrix();
}

void KrustyKrab::DrawRoofDetails()
{
    DrawBox(3.5f, 10.8f, -1.0f, 0.15f, 2.8f, 0.15f, 0.25f, 0.25f, 0.28f);
    DrawBox(3.5f, 12.1f, -1.0f, 2.2f, 0.12f, 0.12f, 0.25f, 0.25f, 0.28f);
}

void KrustyKrab::DrawEntranceSteps()
{
    DrawBox(0.0f, 0.15f, 7.2f, 5.2f, 0.3f, 2.0f, 0.42f, 0.24f, 0.10f);
}