#include "RestaurantLighting.h"

void RestaurantLighting::Setup()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_LIGHT2);
    glEnable(GL_LIGHT3);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE);
    GLfloat globalAmbient[] = { 0.32f, 0.36f, 0.42f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);

    
    GLfloat warmDiffuse[] = { 1.0f, 0.85f, 0.58f, 1.0f };
    GLfloat warmSpecular[] = { 0.6f, 0.5f, 0.3f, 1.0f };
    GLfloat insidePos[] = { 0.0f, 6.5f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_DIFFUSE, warmDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, warmSpecular);
    glLightfv(GL_LIGHT0, GL_POSITION, insidePos);

    
    GLfloat blueDiffuse[] = { 0.35f, 0.58f, 0.90f, 1.0f };
    GLfloat outsideDir[] = { -8.0f, 18.0f, 14.0f, 0.0f };
    glLightfv(GL_LIGHT1, GL_DIFFUSE, blueDiffuse);
    glLightfv(GL_LIGHT1, GL_POSITION, outsideDir);

    GLfloat doorLight[] = { 1.0f, 0.65f, 0.25f, 1.0f };
    GLfloat leftPos[] = { -2.8f, 4.4f, 6.8f, 1.0f };
    glLightfv(GL_LIGHT2, GL_DIFFUSE, doorLight);
    glLightfv(GL_LIGHT2, GL_POSITION, leftPos);

    
    GLfloat rightPos[] = { 2.8f, 4.4f, 6.8f, 1.0f };
    glLightfv(GL_LIGHT3, GL_DIFFUSE, doorLight);
    glLightfv(GL_LIGHT3, GL_POSITION, rightPos);
    UpdateLights();
}

void RestaurantLighting::DrawLamp(float x, float y, float z)
{
    glPushMatrix();
    glTranslatef(x, y, z);


    glColor3f(0.22f, 0.14f, 0.08f);
    glPushMatrix();
    glTranslatef(0.0f, 0.22f, 0.0f);
    glScalef(0.28f, 0.35f, 0.28f);
    glutSolidCube(1.0f);
    glPopMatrix();
    glDisable(GL_LIGHTING);
    if (doorLightsOn)
        glColor3f(1.0f, 0.85f, 0.35f); // مضاء
    else
        glColor3f(0.35f, 0.35f, 0.32f); // مطفأ
    







    glutSolidSphere(0.26f, 16, 16);
    glEnable(GL_LIGHTING);

    glPopMatrix();
}

void RestaurantLighting::DrawHangingLamp(float x, float y, float z)
{
    glPushMatrix();
    glTranslatef(x, y, z);

   
    glColor3f(0.2f, 0.2f, 0.2f);
    glPushMatrix();
    glTranslatef(0.0f, 1.2f, 0.0f);
    glScalef(0.06f, 2.4f, 0.06f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glColor3f(0.18f, 0.32f, 0.38f);
    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidCone(0.65f, 0.45f, 16, 4);
    glPopMatrix();


    glDisable(GL_LIGHTING);
    
    if (interiorLightOn)
        glColor3f(1.0f, 0.90f, 0.55f); // مضاء
    else
        glColor3f(0.35f, 0.35f, 0.32f); // مطفأ






    glPushMatrix();
    glTranslatef(0.0f, -0.08f, 0.0f);
    glutSolidSphere(0.22f, 12, 12);
    glPopMatrix();
    glEnable(GL_LIGHTING);

    glPopMatrix();
}

void RestaurantLighting::DrawExteriorLights()
{
    DrawLamp(-2.8f, 4.4f, 6.6f);
    DrawLamp(2.8f, 4.4f, 6.6f);
}

void RestaurantLighting::DrawInteriorLights()
{
    DrawHangingLamp(-5.0f, 6.5f, 0.5f);
    DrawHangingLamp(0.0f, 6.5f, 0.5f);
    DrawHangingLamp(5.0f, 6.5f, 0.5f);
    DrawHangingLamp(0.0f, 6.5f, -3.5f);
}
RestaurantLighting::RestaurantLighting()
{
    interiorLightOn = true;
    doorLightsOn = true;
}

void RestaurantLighting::UpdateLights()
{
    if (interiorLightOn)
        glEnable(GL_LIGHT0);
    else
        glDisable(GL_LIGHT0);

    if (doorLightsOn)
    {
        glEnable(GL_LIGHT2);
        glEnable(GL_LIGHT3);
    }
    else
    {
        glDisable(GL_LIGHT2);
        glDisable(GL_LIGHT3);
    }
}