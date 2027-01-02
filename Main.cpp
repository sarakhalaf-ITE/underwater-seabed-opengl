#include <GL/glut.h>

#include "KrustyKrab.h"
#include "RestaurantInterior.h"
#include "RestaurantLighting.h"
#include "RestaurantMaterials.h"
#include "Camera.h"
#include "Collision.h"
#include "RestaurantEnvironment.h"

KrustyKrab restaurant;
RestaurantInterior interior;
RestaurantLighting lighting;
RestaurantMaterials materials;
Camera camera;
Collision collision;
RestaurantEnvironment environment;

float zoomFOV = 60.0f;

void updateProjection()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(zoomFOV, 800.0 / 600.0, 0.1, 200.0);
    glMatrixMode(GL_MODELVIEW);
}






void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    camera.apply();

    lighting.Setup();

    lighting.UpdateLights();
    materials.SetupWood();
    restaurant.Draw();

    materials.SetupFloorWood();
    interior.Draw();
    environment.Draw();

    lighting.DrawExteriorLights();
    lighting.DrawInteriorLights();

   
    materials.SetupGlass();
  
    materials.DrawGlass(-6.6f, 3.0f, 6.15f, 5.6f, 2.9f, 0.0f);
    materials.DrawGlass(6.6f, 3.0f, 6.15f, 5.6f, 2.9f, 0.0f);
    
    materials.DrawGlass(-11.15f, 3.2f, 0.0f, 6.0f, 2.4f, 90.0f);
    materials.DrawGlass(11.15f, 3.2f, 0.0f, 6.0f, 2.4f, 90.0f);
    materials.EndGlass();

    glutSwapBuffers();
}

void init()
{
   
    glClearColor(0.10f, 0.36f, 0.56f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    restaurant.LoadTextures();
    interior.LoadTextures();


    collision.addBox(-20.0f, -3.5f, 11.95f, 12.45f); 
    collision.addBox(3.5f, 20.0f, 11.95f, 12.45f); 

 
    collision.addBox(-15.9f, -11.7f, 7.8f, 10.6f); 
    collision.addBox(-20.3f, -16.1f, 7.8f, 10.6f); 
    collision.addBox(12.4f, 16.6f, 7.8f, 10.6f); 

    
    collision.addCircle(-16.5f, -3.5f, 2.0f); 
    collision.addCircle(16.5f, -4.0f, 2.0f); 
    collision.addCircle(-22.0f, 6.2f, 2.0f); 
    collision.addCircle(21.5f, 5.8f, 2.0f); 



   
    collision.setBounds(-40.0f, 40.0f, -30.0f, 35.0f, 1.0f);

 
    collision.addBox(-11.4f, -10.6f, -6.2f, 6.2f);   
    collision.addBox(10.6f, 11.4f, -6.2f, 6.2f);   
    collision.addBox(-11.4f, 11.4f, -6.4f, -5.5f);

  
    collision.addBox(-11.4f, -1.8f, 5.6f, 6.4f);   
    collision.addBox(1.8f, 11.4f, 5.6f, 6.4f);     

   
    collision.addBox(-2.7f, 2.7f, -3.4f, -1.6f);

    
    collision.addCircle(-6.8f, 2.2f, 1.6f);
    collision.addCircle(6.8f, 2.2f, 1.6f);
    collision.addCircle(-6.8f, -1.8f, 1.6f);
    collision.addCircle(6.8f, -1.8f, 1.6f);

    updateProjection();
   
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'w':
    case 'W':
        camera.moveZ(-camera.speed, collision);
        break;
    case 's':
    case 'S':
        camera.moveZ(camera.speed, collision);
        break;
    case 'a':
    case 'A':
        camera.moveX(-camera.speed, collision);
        break;
    case 'd':
    case 'D':
        camera.moveX(camera.speed, collision);
        break;
    case '1':
        camera.mode = 0;
        break;
    case '2':
        camera.mode = 1; 
        break;
    case '3':
        camera.mode = 2; 
        break;




    case '+':
    case '=':
        zoomFOV -= 2.0f; 
        if (zoomFOV < 15.0f) zoomFOV = 15.0f; 
        updateProjection();
        break;

    case '-':
    case '_':
        zoomFOV += 2.0f; 
        if (zoomFOV > 95.0f) zoomFOV = 95.0f;
        updateProjection();
        break;

    case 'r':
    case 'R':
        zoomFOV = 60.0f; 
        updateProjection();
        break;

        case 'l':
case 'L':
    lighting.interiorLightOn = !lighting.interiorLightOn;
    glutPostRedisplay();
    break;

case 'o':
case 'O':
    lighting.doorLightsOn = !lighting.doorLightsOn;
    glutPostRedisplay();
    break;




    case 27:
        glutDestroyWindow(glutGetWindow());
        break;
    }
    glutPostRedisplay();
}

void passiveMouse(int x, int y)
{
    camera.lookMouse(x, y);
    glutPostRedisplay();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("SpongeBob - Krusty Krab Restaurant");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutPassiveMotionFunc(passiveMouse);

    glutMainLoop();
    return 0;
}