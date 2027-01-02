#include "RestaurantInterior.h"

RestaurantInterior::RestaurantInterior()
{
    texWoodFloor.texture[0] = 0;
    texKitchenWall.texture[0] = 0;
    texGalleyGrub.texture[0] = 0;
    texOrderHere.texture[0] = 0;
    texWheelTable.texture[0] = 0;
    texBarrelWood.texture[0] = 0;
}

void RestaurantInterior::LoadTextures()
{
    texWoodFloor.Load((char*)"textures/blue.bmp");
    texKitchenWall.Load((char*)"textures/metal.bmp");
    texGalleyGrub.Load((char*)"textures/menu.bmp");
    texOrderHere.Load((char*)"textures/order here.bmp");
    texWheelTable.Load((char*)"textures/weal.bmp");
    texBarrelWood.Load((char*)"textures/wood.bmp");
}
static void DrawPart(float x, float y, float z, float sx, float sy, float sz, float r, float g, float b)
{
    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void RestaurantInterior::DrawTexturedBox(float x, float y, float z, float sx, float sy, float sz,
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

void RestaurantInterior::DrawTexturedQuad(float x, float y, float z, float width, float height, GLTexture& tex)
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

void RestaurantInterior::Draw()
{
    DrawFloor();
    DrawBackKitchenWall();
    DrawCounter();
    DrawCashRegister();
    DrawMenuBoard();
    DrawTables();
    DrawChairs();
    DrawDecorations();
}

void RestaurantInterior::DrawFloor()
{
    DrawTexturedBox(0.0f, 0.0f, 0.0f, 22.0f, 0.12f, 12.0f, texWoodFloor, 4.0f, 2.5f);
}

void RestaurantInterior::DrawBackKitchenWall()
{
    DrawTexturedBox(0.0f, 2.8f, -5.65f, 21.4f, 5.2f, 0.25f, texKitchenWall, 3.0f, 1.5f);

    float doorX[2] = { -6.5f, 6.5f };
    for (int i = 0; i < 2; i++)
    {
        DrawPart(doorX[i], 2.1f, -5.45f, 2.2f, 4.0f, 0.15f, 0.48f, 0.56f, 0.68f);
        glColor3f(0.25f, 0.35f, 0.45f);
        glPushMatrix();
        glTranslatef(doorX[i], 3.0f, -5.32f);
        glutSolidTorus(0.10f, 0.42f, 10, 20);
        glPopMatrix();
    }

    DrawPart(0.0f, 2.8f, -5.48f, 3.0f, 2.0f, 0.2f, 0.30f, 0.38f, 0.48f);
    DrawPart(0.0f, 2.8f, -5.40f, 2.4f, 1.5f, 0.1f, 0.15f, 0.20f, 0.25f);
}

void RestaurantInterior::DrawCounter()
{
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -2.5f);
    DrawPart(0.0f, 1.1f, 0.0f, 5.2f, 1.4f, 1.6f, 0.90f, 0.90f, 0.88f);
    DrawPart(0.0f, 0.45f, 0.0f, 5.3f, 0.35f, 1.68f, 0.82f, 0.15f, 0.15f);
    DrawPart(0.0f, 1.9f, 0.0f, 5.5f, 0.22f, 1.85f, 0.40f, 0.22f, 0.09f);
    glPopMatrix();
}

void RestaurantInterior::DrawCashRegister()
{
    glPushMatrix();
    glTranslatef(0.0f, 2.25f, -2.5f);
    DrawPart(0.0f, 0.0f, 0.0f, 0.9f, 0.5f, 0.7f, 0.35f, 0.38f, 0.42f);
    DrawPart(0.0f, 0.42f, -0.1f, 0.7f, 0.4f, 0.4f, 0.22f, 0.25f, 0.28f);
    DrawPart(0.0f, 0.42f, 0.12f, 0.55f, 0.25f, 0.05f, 0.85f, 0.95f, 0.80f);
    glPopMatrix();
}

void RestaurantInterior::DrawMenuBoard()
{
    DrawPart(-3.5f, 4.4f, -3.5f, 2.6f, 2.2f, 0.14f, 0.88f, 0.78f, 0.58f);
    if (texGalleyGrub.texture[0] != 0)
        DrawTexturedQuad(-3.5f, 4.4f, -3.41f, 2.4f, 2.0f, texGalleyGrub);
    else
        DrawPart(-3.5f, 4.4f, -3.41f, 2.2f, 1.8f, 0.04f, 0.25f, 0.18f, 0.12f);

    DrawPart(0.0f, 4.5f, -3.5f, 1.8f, 1.1f, 0.14f, 0.35f, 0.68f, 0.25f);
    if (texOrderHere.texture[0] != 0)
        DrawTexturedQuad(0.0f, 4.5f, -3.41f, 1.65f, 0.95f, texOrderHere);

    DrawPart(-4.4f, 5.8f, -3.5f, 0.08f, 2.2f, 0.08f, 0.82f, 0.75f, 0.55f);
    DrawPart(-2.6f, 5.8f, -3.5f, 0.08f, 2.2f, 0.08f, 0.82f, 0.75f, 0.55f);
    DrawPart(0.0f, 5.8f, -3.5f, 0.08f, 2.2f, 0.08f, 0.82f, 0.75f, 0.55f);
}

void RestaurantInterior::DrawWheelTable(float x, float z)
{
    glPushMatrix();
    glTranslatef(x, 0.0f, z);

    DrawPart(0.0f, 0.65f, 0.0f, 0.28f, 1.3f, 0.28f, 0.28f, 0.32f, 0.38f);

    glPushMatrix();
    glTranslatef(0.0f, 1.32f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    GLUquadric* quad = gluNewQuadric();
    if (texWheelTable.texture[0] != 0)
    {
        texWheelTable.Use();
        glColor3f(1.0f, 1.0f, 1.0f);
        gluQuadricTexture(quad, GL_TRUE);
    }
    else
    {
        glColor3f(0.95f, 0.82f, 0.25f);
    }
    gluDisk(quad, 0.0f, 1.35f, 24, 1);
    if (texWheelTable.texture[0] != 0) glDisable(GL_TEXTURE_2D);
    gluDeleteQuadric(quad);
    glPopMatrix();

    glColor3f(0.80f, 0.16f, 0.16f);
    glPushMatrix();
    glTranslatef(0.0f, 1.32f, 0.0f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidTorus(0.14f, 1.35f, 10, 24);
    glPopMatrix();

    glPopMatrix();
}

void RestaurantInterior::DrawBarrel(float x, float y, float z, float scale)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scale, scale, scale);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);

    GLUquadric* quad = gluNewQuadric();
    if (texBarrelWood.texture[0] != 0)
    {
        texBarrelWood.Use();
        glColor3f(1.0f, 1.0f, 1.0f);
        gluQuadricTexture(quad, GL_TRUE);
    }
    else
    {
        glColor3f(0.52f, 0.32f, 0.14f);
    }
    gluCylinder(quad, 0.48f, 0.44f, 0.95f, 16, 4);
    glTranslatef(0.0f, 0.0f, 0.95f);
    gluDisk(quad, 0.0f, 0.44f, 16, 1);
    if (texBarrelWood.texture[0] != 0) glDisable(GL_TEXTURE_2D);
    gluDeleteQuadric(quad);

    glPopMatrix();
}

void RestaurantInterior::DrawFishingNet(float x, float y, float z, float width, float height, bool facingRight)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glColor3f(0.82f, 0.72f, 0.50f);
    glLineWidth(2.0f);
    float offsetX = facingRight ? 0.05f : -0.05f;
    glBegin(GL_LINES);
    for (float dz = -width * 0.5f; dz <= width * 0.5f; dz += 0.6f)
    {
        glVertex3f(offsetX, -height * 0.5f, dz);
        glVertex3f(offsetX, height * 0.5f, dz + 0.5f);
        glVertex3f(offsetX, height * 0.5f, dz);
        glVertex3f(offsetX, -height * 0.5f, dz + 0.5f);
    }
    glEnd();
    glLineWidth(1.0f);
    glPopMatrix();
}

void RestaurantInterior::DrawTables()
{
    DrawWheelTable(-6.8f, 2.2f);
    DrawWheelTable(6.8f, 2.2f);
    DrawWheelTable(-6.8f, -1.8f);
    DrawWheelTable(6.8f, -1.8f);
}

void RestaurantInterior::DrawChairs()
{
    DrawBarrel(-8.6f, 0.0f, 2.2f);
    DrawBarrel(-5.0f, 0.0f, 2.2f);
    DrawBarrel(5.0f, 0.0f, 2.2f);
    DrawBarrel(8.6f, 0.0f, 2.2f);
    DrawBarrel(-8.6f, 0.0f, -1.8f);
    DrawBarrel(-5.0f, 0.0f, -1.8f);
    DrawBarrel(5.0f, 0.0f, -1.8f);
    DrawBarrel(8.6f, 0.0f, -1.8f);
}

void RestaurantInterior::DrawDecorations()
{
    DrawPart(-8.0f, 5.95f, -5.2f, 2.2f, 1.1f, 1.2f, 0.52f, 0.30f, 0.58f);
    DrawPart(-5.4f, 6.00f, -5.1f, 1.8f, 1.2f, 1.2f, 0.56f, 0.34f, 0.62f);
    DrawPart(-6.7f, 7.05f, -5.15f, 1.6f, 1.0f, 1.1f, 0.48f, 0.26f, 0.54f);

    DrawBarrel(5.8f, 5.4f, -5.1f, 1.15f);
    DrawBarrel(7.2f, 5.4f, -5.1f, 1.25f);

    DrawPart(-0.2f, 6.8f, -5.3f, 0.85f, 2.8f, 0.85f, 0.38f, 0.46f, 0.58f);
    DrawPart(0.6f, 8.1f, -5.3f, 1.8f, 0.75f, 0.85f, 0.38f, 0.46f, 0.58f);

    
    DrawFishingNet(-10.65f, 3.6f, -3.5f, 3.2f, 2.2f, true);
    DrawFishingNet(10.65f, 3.6f, -3.5f, 3.2f, 2.2f, false);

    
    DrawPart(-1.7f, 2.04f, -2.4f, 1.0f, 0.06f, 0.7f, 0.82f, 0.22f, 0.18f);
    DrawPart(-1.7f, 2.11f, -2.4f, 0.42f, 0.08f, 0.42f, 0.85f, 0.62f, 0.30f);
    DrawPart(-1.7f, 2.18f, -2.4f, 0.44f, 0.06f, 0.44f, 0.38f, 0.20f, 0.10f);
    DrawPart(-1.7f, 2.23f, -2.4f, 0.42f, 0.03f, 0.42f, 0.96f, 0.85f, 0.18f);
    DrawPart(-1.7f, 2.29f, -2.4f, 0.40f, 0.09f, 0.40f, 0.88f, 0.66f, 0.34f);


    DrawPart(1.6f, 2.25f, -2.4f, 0.24f, 0.46f, 0.24f, 0.88f, 0.14f, 0.14f);
    DrawPart(1.6f, 2.50f, -2.4f, 0.26f, 0.05f, 0.26f, 0.95f, 0.95f, 0.95f);
    DrawPart(1.6f, 2.66f, -2.4f, 0.04f, 0.30f, 0.04f, 0.95f, 0.95f, 0.95f);

    DrawPart(6.8f, 1.56f, 2.2f, 0.26f, 0.48f, 0.26f, 0.88f, 0.12f, 0.12f);
    DrawPart(6.8f, 1.82f, 2.2f, 0.28f, 0.05f, 0.28f, 0.95f, 0.95f, 0.95f);
    DrawPart(6.8f, 1.98f, 2.2f, 0.04f, 0.30f, 0.04f, 0.95f, 0.95f, 0.95f);
}