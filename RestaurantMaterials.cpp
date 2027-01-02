#include "RestaurantMaterials.h"

void RestaurantMaterials::SetupWood()
{
    GLfloat ambient[] = { 0.30f, 0.16f, 0.07f, 1.0f };
    GLfloat diffuse[] = { 0.65f, 0.38f, 0.16f, 1.0f };
    GLfloat specular[] = { 0.15f, 0.10f, 0.05f, 1.0f };
    GLfloat shininess = 18.0f;

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}

void RestaurantMaterials::SetupDarkWood()
{
    GLfloat ambient[] = { 0.18f, 0.09f, 0.04f, 1.0f };
    GLfloat diffuse[] = { 0.38f, 0.19f, 0.08f, 1.0f };
    GLfloat specular[] = { 0.12f, 0.08f, 0.04f, 1.0f };
    GLfloat shininess = 12.0f;

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}

void RestaurantMaterials::SetupMetal()
{
    GLfloat ambient[] = { 0.25f, 0.28f, 0.32f, 1.0f };
    GLfloat diffuse[] = { 0.60f, 0.65f, 0.72f, 1.0f };
    GLfloat specular[] = { 0.90f, 0.92f, 0.98f, 1.0f };
    GLfloat shininess = 85.0f;

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}

void RestaurantMaterials::SetupRedFabric()
{
    GLfloat ambient[] = { 0.30f, 0.04f, 0.04f, 1.0f };
    GLfloat diffuse[] = { 0.78f, 0.10f, 0.10f, 1.0f };
    GLfloat specular[] = { 0.20f, 0.08f, 0.08f, 1.0f };
    GLfloat shininess = 10.0f;

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}

void RestaurantMaterials::SetupFloorWood()
{
    GLfloat ambient[] = { 0.20f, 0.30f, 0.14f, 1.0f };
    GLfloat diffuse[] = { 0.45f, 0.68f, 0.25f, 1.0f };
    GLfloat specular[] = { 0.10f, 0.12f, 0.08f, 1.0f };
    GLfloat shininess = 12.0f;

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}

void RestaurantMaterials::SetupGlass()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
}

void RestaurantMaterials::EndGlass()
{
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void RestaurantMaterials::DrawGlass(float x, float y, float z, float width, float height, float rotY)
{
    glPushMatrix();
    glDisable(GL_LIGHTING);

    glTranslatef(x, y, z);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);

    glColor4f(0.35f, 0.80f, 1.0f, 0.28f);
    glPushMatrix();
    glScalef(width, height, 0.06f);
    glutSolidCube(1.0f);
    glPopMatrix();

   
    glColor4f(0.90f, 0.97f, 1.0f, 0.55f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex3f(-width * 0.35f, -height * 0.38f, 0.04f);
    glVertex3f(-width * 0.10f, height * 0.38f, 0.04f);
    glVertex3f(width * 0.05f, -height * 0.38f, 0.04f);
    glVertex3f(width * 0.30f, height * 0.38f, 0.04f);
    glEnd();
    glLineWidth(1.0f);

    glEnable(GL_LIGHTING);
    glPopMatrix();
}