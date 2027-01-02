#include <Windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cmath>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")

// ======================================
// SECTION 4 : MARINE PORT
// ======================================

float portTime = 0.0f;
float rocketProgress = 0.0f;

// ======================================
// DRAW CUBE
// ======================================

void Port4_Box(float x, float y, float z,
               float sx, float sy, float sz)
{
    glPushMatrix();

    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);

    glBegin(GL_QUADS);

    // Front
    glVertex3f(-0.5f,-0.5f, 0.5f);
    glVertex3f( 0.5f,-0.5f, 0.5f);
    glVertex3f( 0.5f, 0.5f, 0.5f);
    glVertex3f(-0.5f, 0.5f, 0.5f);

    // Back
    glVertex3f(-0.5f,-0.5f,-0.5f);
    glVertex3f(-0.5f, 0.5f,-0.5f);
    glVertex3f( 0.5f, 0.5f,-0.5f);
    glVertex3f( 0.5f,-0.5f,-0.5f);

    // Left
    glVertex3f(-0.5f,-0.5f,-0.5f);
    glVertex3f(-0.5f,-0.5f, 0.5f);
    glVertex3f(-0.5f, 0.5f, 0.5f);
    glVertex3f(-0.5f, 0.5f,-0.5f);

    // Right
    glVertex3f(0.5f,-0.5f,-0.5f);
    glVertex3f(0.5f, 0.5f,-0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f,-0.5f, 0.5f);

    // Top
    glVertex3f(-0.5f,0.5f,-0.5f);
    glVertex3f(-0.5f,0.5f, 0.5f);
    glVertex3f( 0.5f,0.5f, 0.5f);
    glVertex3f( 0.5f,0.5f,-0.5f);

    // Bottom
    glVertex3f(-0.5f,-0.5f,-0.5f);
    glVertex3f( 0.5f,-0.5f,-0.5f);
    glVertex3f( 0.5f,-0.5f, 0.5f);
    glVertex3f(-0.5f,-0.5f, 0.5f);

    glEnd();

    glPopMatrix();
}

// ======================================
// DRAW SPHERE
// ======================================

void Port4_Sphere(float x, float y, float z,
                  float radius)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    const float PI = 3.14159265f;

    for (int i = 0; i < 16; i++)
    {
        float lat1 = -PI / 2 + PI * i / 16;
        float lat2 = -PI / 2 + PI * (i + 1) / 16;

        glBegin(GL_QUAD_STRIP);

        for (int j = 0; j <= 24; j++)
        {
            float lon = 2 * PI * j / 24;

            float x1 = cos(lat1) * cos(lon);
            float y1 = sin(lat1);
            float z1 = cos(lat1) * sin(lon);

            float x2 = cos(lat2) * cos(lon);
            float y2 = sin(lat2);
            float z2 = cos(lat2) * sin(lon);

            glVertex3f(radius*x1, radius*y1, radius*z1);
            glVertex3f(radius*x2, radius*y2, radius*z2);
        }

        glEnd();
    }

    glPopMatrix();
}

// ======================================
// SEA WATER
// ======================================

void Port4_Water()
{
    glColor3f(0.0f, 0.30f, 0.65f);

    glBegin(GL_QUADS);

    glVertex3f(-8, 0, -6);
    glVertex3f( 8, 0, -6);
    glVertex3f( 8, 0,  6);
    glVertex3f(-8, 0,  6);

    glEnd();

    // Moving waves
    glColor3f(0.3f, 0.8f, 1.0f);

    glBegin(GL_LINES);

    for (int i = -7; i <= 7; i++)
    {
        float z = 2.0f * sin(portTime + i);

        glVertex3f(i, 0.03f, z);
        glVertex3f(i + 0.5f, 0.03f, z + 0.2f);
    }

    glEnd();
}

// ======================================
// WOODEN DOCK
// ======================================

void Port4_Dock()
{
    for (int i = 0; i < 10; i++)
    {
        glColor3f(0.48f, 0.25f, 0.10f);

        Port4_Box(-2.5f + i * 0.5f,
                  0.3f, 0,
                  0.48f, 0.18f, 3.5f);
    }

    glColor3f(0.25f, 0.12f, 0.05f);

    for (int i = 0; i < 5; i++)
    {
        Port4_Box(-2.5f + i, -0.3f, -1.5f,
                  0.15f, 1.0f, 0.15f);

        Port4_Box(-2.5f + i, -0.3f, 1.5f,
                  0.15f, 1.0f, 0.15f);
    }

    glColor3f(0.3f, 0.18f, 0.08f);

    Port4_Box(0, 0.85f, -1.5f,
              5.0f, 0.12f, 0.12f);
}

// ======================================
// BOAT
// ======================================

void Port4_Boat(float x, float z,
                float scale, float movement)
{
    glPushMatrix();

    glTranslatef(x + movement, 0.2f, z);
    glScalef(scale, scale, scale);

    // Boat body
    glColor3f(0.45f, 0.18f, 0.06f);

    glBegin(GL_QUADS);
	glVertex3f(-0.9f, 0.3f, -0.4f);
    glVertex3f( 0.9f, 0.3f, -0.4f);
    glVertex3f( 0.6f,-0.1f, -0.4f);
    glVertex3f(-0.6f,-0.1f, -0.4f);

    glEnd();

    // Cabin
    glColor3f(0.9f, 0.85f, 0.55f);

    Port4_Box(0, 0.55f, 0,
              0.7f, 0.5f, 0.5f);

    // Windows
    glColor3f(0.1f, 0.65f, 0.85f);

    Port4_Box(0, 0.6f, -0.27f,
              0.35f, 0.2f, 0.03f);

    // Mast
    glColor3f(0.15f, 0.1f, 0.05f);

    glBegin(GL_LINES);

    glVertex3f(0, 0.8f, 0);
    glVertex3f(0, 1.8f, 0);

    glEnd();

    // Sail
    glColor3f(1, 1, 1);

    glBegin(GL_TRIANGLES);

    glVertex3f(0, 0.9f, 0);
    glVertex3f(0, 1.7f, 0);
    glVertex3f(0.5f, 1.1f, 0);

    glEnd();

    glPopMatrix();
}

// ======================================
// BUOYS
// ======================================

void Port4_Buoy(float x, float z)
{
    float bob = 0.08f * sin(portTime * 2 + x);

    glColor3f(1.0f, 0.15f, 0.05f);

    Port4_Sphere(x, 0.2f + bob, z, 0.22f);

    glColor3f(1.0f, 1.0f, 0.0f);

    Port4_Box(x, 0.5f + bob, z,
              0.08f, 0.15f, 0.08f);
}

// ======================================
// ROCKET PLATFORM
// ======================================

void Port4_Platform()
{
    glColor3f(0.3f, 0.35f, 0.4f);

    Port4_Box(4, 0.4f, 0,
              2.5f, 0.5f, 2.5f);

    glColor3f(0.5f, 0.5f, 0.55f);

    Port4_Box(3.1f, 1.0f, 0,
              0.2f, 1.0f, 0.2f);

    Port4_Box(4.9f, 1.0f, 0,
              0.2f, 1.0f, 0.2f);

    glColor3f(0.7f, 0.7f, 0.7f);

    Port4_Box(3.7f, 1.2f, 0,
              0.08f, 1.5f, 0.08f);

    Port4_Box(4.3f, 1.2f, 0,
              0.08f, 1.5f, 0.08f);
}

// ======================================
// ROCKET - SINE WAVE
// ======================================

void Port4_Rocket()
{
    float x = 4.0f +
        0.9f * sin(rocketProgress * 6.28f);

    float y = 1.8f + rocketProgress * 6.0f;

    glPushMatrix();

    glTranslatef(x, y, 0);

    // Body
    glColor3f(0.85f, 0.15f, 0.1f);

    Port4_Box(0, 0, 0,
              0.35f, 1.0f, 0.35f);

    // Nose
    glColor3f(1.0f, 0.7f, 0.0f);

    glBegin(GL_TRIANGLES);

    glVertex3f(-0.18f, 0.5f, 0);
    glVertex3f( 0.18f, 0.5f, 0);
    glVertex3f(0, 1.0f, 0);

    glEnd();

    // Fins
    glColor3f(0.15f, 0.15f, 0.2f);

    glBegin(GL_TRIANGLES);

    glVertex3f(-0.17f,-0.3f, 0);
    glVertex3f(-0.5f, -0.65f, 0);
    glVertex3f(-0.17f,-0.5f, 0);

    glVertex3f(0.17f,-0.3f, 0);
    glVertex3f(0.5f,-0.65f, 0);
    glVertex3f(0.17f,-0.5f, 0);

    glEnd();

    // Flame
    glColor3f(1.0f, 0.35f, 0.0f);

    glBegin(GL_TRIANGLES);

    glVertex3f(-0.12f,-0.5f, 0);
    glVertex3f(0.12f,-0.5f, 0);
    glVertex3f(0,-1.0f, 0);

    glEnd();

    glPopMatrix();
}

// ======================================
// UPDATE ANIMATION
// ======================================

void Port4_Update(float deltaTime)
{
    portTime += deltaTime;

    rocketProgress += deltaTime * 0.18f;

    if (rocketProgress > 1.0f)
        rocketProgress = 0.0f;
}

// ======================================
// DRAW SECTION 4
// ======================================

void DrawSection4()
{
    glPushMatrix();

    Port4_Water();

    Port4_Dock();

    Port4_Boat(-1.0f, 3.0f, 0.8f,
               0.4f * sin(portTime));

    Port4_Boat(1.0f, -3.0f, 0.65f,
               0.3f * sin(portTime + 1.0f));

    Port4_Buoy(-4.0f, 2.0f);

    Port4_Buoy(5.0f, -3.0f);

    Port4_Buoy(6.0f, 3.0f);

    Port4_Platform();

    Port4_Rocket();

    glPopMatrix();
}