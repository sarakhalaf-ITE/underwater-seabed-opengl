#include "RestaurantEnvironment.h"
#include <math.h>

RestaurantEnvironment::RestaurantEnvironment()
{
}

static void DrawEnvBox(float x, float y, float z, float sx, float sy, float sz, float r, float g, float b)
{
    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void RestaurantEnvironment::Draw()
{
    glPushMatrix();
    DrawRoadAndPathway();
    DrawOutdoorSeating();
    DrawRopeFence();
    DrawRocksAndCorals();
    glPopMatrix();
}

void RestaurantEnvironment::DrawRoadAndPathway()
{
   
    DrawEnvBox(0.0f, -0.04f, 15.5f, 70.0f, 0.08f, 6.5f, 0.42f, 0.46f, 0.48f);

    
    DrawEnvBox(0.0f, -0.03f, 10.2f, 5.8f, 0.08f, 5.2f, 0.48f, 0.52f, 0.54f);

    
    for (float z = 8.0f; z <= 12.2f; z += 1.4f)
    {
        DrawEnvBox(-3.0f, 0.02f, z, 0.35f, 0.10f, 0.7f, 0.65f, 0.62f, 0.54f);
        DrawEnvBox(3.0f, 0.02f, z, 0.35f, 0.10f, 0.7f, 0.65f, 0.62f, 0.54f);
    }
}

void RestaurantEnvironment::DrawUmbrellaTable(float x, float z, float r, float g, float b)
{
    glPushMatrix();
    glTranslatef(x, 0.0f, z);

   
    glColor3f(0.42f, 0.26f, 0.14f);
    glPushMatrix();
    glTranslatef(0.0f, 0.65f, 0.0f);
    glScalef(0.22f, 1.3f, 0.22f);
    glutSolidCube(1.0f);
    glPopMatrix();

   
    glColor3f(0.82f, 0.68f, 0.44f);
    glPushMatrix();
    glTranslatef(0.0f, 1.32f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    GLUquadric* quad = gluNewQuadric();
    gluDisk(quad, 0.0f, 1.25f, 20, 1);
    glPopMatrix();

  
    glColor3f(0.55f, 0.55f, 0.58f);
    glPushMatrix();
    glTranslatef(0.0f, 1.32f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quad, 0.07f, 0.07f, 2.6f, 12, 2);
    glPopMatrix();

 
    glColor3f(r, g, b);
    glPushMatrix();
    glTranslatef(0.0f, 3.65f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidCone(2.15f, 0.95f, 16, 4);
    glPopMatrix();

    float chairX[2] = { -1.65f, 1.65f };
    for (int i = 0; i < 2; i++)
    {
        glColor3f(0.52f, 0.32f, 0.16f);
        glPushMatrix();
        glTranslatef(chairX[i], 0.0f, 0.0f);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quad, 0.38f, 0.36f, 0.75f, 12, 2);
        glTranslatef(0.0f, 0.0f, 0.75f);
        gluDisk(quad, 0.0f, 0.36f, 12, 1);
        glPopMatrix();
    }

    gluDeleteQuadric(quad);
    glPopMatrix();
}

void RestaurantEnvironment::DrawOutdoorSeating()
{
   
    DrawUmbrellaTable(-13.8f, 9.2f, 0.88f, 0.22f, 0.20f);
    DrawUmbrellaTable(-18.2f, 9.2f, 0.92f, 0.55f, 0.18f);

   
    DrawUmbrellaTable(14.5f, 9.2f, 0.88f, 0.22f, 0.20f);
}

void RestaurantEnvironment::DrawFencePost(float x, float z)
{
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glColor3f(0.46f, 0.30f, 0.16f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    GLUquadric* quad = gluNewQuadric();
    gluCylinder(quad, 0.20f, 0.18f, 1.45f, 10, 2);
    gluDeleteQuadric(quad);
    glPopMatrix();
}

void RestaurantEnvironment::DrawRopeFence()
{
   
    float leftPosts[] = { -20.0f, -15.5f, -11.0f, -6.5f, -3.5f };
    float rightPosts[] = { 3.5f,   6.5f,  11.0f, 15.5f, 20.0f };
    float fenceZ = 12.2f;

    for (int i = 0; i < 5; i++)
    {
        DrawFencePost(leftPosts[i], fenceZ);
        DrawFencePost(rightPosts[i], fenceZ);
    }

    glColor3f(0.82f, 0.72f, 0.48f);
    glLineWidth(4.0f);
    for (int i = 0; i < 4; i++)
    {
        glBegin(GL_LINE_STRIP);
        for (int s = 0; s <= 10; s++)
        {
            float t = (float)s / 10.0f;
            float x = leftPosts[i] + (leftPosts[i + 1] - leftPosts[i]) * t;
            float y = 1.15f - sinf(t * 3.14159265f) * 0.28f;
            glVertex3f(x, y, fenceZ);
        }
        glEnd();

        glBegin(GL_LINE_STRIP);
        for (int s = 0; s <= 10; s++)
        {
            float t = (float)s / 10.0f;
            float x = rightPosts[i] + (rightPosts[i + 1] - rightPosts[i]) * t;
            float y = 1.15f - sinf(t * 3.14159265f) * 0.28f;
            glVertex3f(x, y, fenceZ);
        }
        glEnd();
    }
    glLineWidth(1.0f);
}

void RestaurantEnvironment::DrawCoralCluster(float x, float z, float scale, float r, float g, float b)
{
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glScalef(scale, scale, scale);
    glColor3f(r, g, b);

    GLUquadric* quad = gluNewQuadric();

  
    float offsets[3][2] = { { 0.0f, 0.0f },{ -0.45f, 0.25f },{ 0.45f, -0.2f } };
    float heights[3] = { 2.2f, 1.5f, 1.8f };
    for (int i = 0; i < 3; i++)
    {
        glPushMatrix();
        glTranslatef(offsets[i][0], 0.0f, offsets[i][1]);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        gluCylinder(quad, 0.24f, 0.16f, heights[i], 10, 2);
        glTranslatef(0.0f, 0.0f, heights[i]);
        glutSolidSphere(0.18f, 10, 8);
        glPopMatrix();
    }

    gluDeleteQuadric(quad);
    glPopMatrix();
}

void RestaurantEnvironment::DrawSeaweed(float x, float z, float height)
{
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glColor3f(0.18f, 0.62f, 0.36f);

    for (int strand = -1; strand <= 1; strand++)
    {
        glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= 6; i++)
        {
            float t = (float)i / 6.0f;
            float y = t * height;
            float sway = sinf(t * 4.0f + strand) * 0.25f;
            glVertex3f(strand * 0.32f + sway - 0.14f, y, 0.0f);
            glVertex3f(strand * 0.32f + sway + 0.14f, y, 0.0f);
        }
        glEnd();
    }

    glPopMatrix();
}

void RestaurantEnvironment::DrawStarfish(float x, float z, float r, float g, float b)
{
    glPushMatrix();
    glTranslatef(x, 0.05f, z);
    glColor3f(r, g, b);
    glutSolidSphere(0.28f, 8, 6);
    for (int i = 0; i < 5; i++)
    {
        glPushMatrix();
        glRotatef(i * 72.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.35f, 0.0f, 0.0f);
        glScalef(0.45f, 0.12f, 0.18f);
        glutSolidSphere(1.0f, 8, 6);
        glPopMatrix();
    }
    glPopMatrix();
}

void RestaurantEnvironment::DrawRocksAndCorals()
{
 
    float rockPos[4][3] = {
        { -16.5f, 0.6f, -3.5f },
        { 16.5f, 0.7f, -4.0f },
        { -22.5f, 0.5f,  7.0f },
        { 22.0f, 0.6f,  6.5f }
    };
    glColor3f(0.45f, 0.48f, 0.55f);
    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();
        glTranslatef(rockPos[i][0], rockPos[i][1] * 0.5f, rockPos[i][2]);
        glScalef(1.8f, rockPos[i][1] * 1.4f, 1.4f);
        glutSolidSphere(1.0f, 12, 10);
        glPopMatrix();
    }
    DrawCoralCluster(-17.0f, -2.5f, 1.15f, 0.90f, 0.35f, 0.55f);
    DrawCoralCluster(17.5f, -2.8f, 1.25f, 0.95f, 0.58f, 0.20f);
    DrawCoralCluster(-21.5f, 5.5f, 1.00f, 0.62f, 0.35f, 0.85f);
    DrawCoralCluster(21.0f, 5.2f, 1.10f, 0.90f, 0.38f, 0.62f);


    DrawSeaweed(-13.5f, -5.5f, 4.2f);
    DrawSeaweed(13.8f, -5.8f, 4.8f);
    DrawSeaweed(-22.0f, 10.5f, 3.8f);
    DrawSeaweed(22.0f, 10.5f, 4.0f);

  
    DrawStarfish(-12.5f, 11.2f, 0.95f, 0.38f, 0.25f);
    DrawStarfish(12.2f, 11.0f, 0.95f, 0.80f, 0.22f);
}