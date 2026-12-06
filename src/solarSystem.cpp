#include "solarSystem.h"
#include "camera.h"
#include "skybox.h"
#include "lighting.h"
#include "planet.h"
#include <GL/freeglut.h>
#include <cmath>
#include <cstdlib>

static const float PI = 3.14159265f;

static Camera camera;
static bool  paused = false;
static float timeScale = 0.3f;

static float fov = 60.0f;                 // champ de vision = niveau de zoom
static int   winW = 1200, winH = 800;

static void initOpenGL()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    initSkybox("assets/texture/2k_stars_milky_way.jpg");
    initPlanets();
    initLighting();
}

static void applyProjection()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float aspect = static_cast<float>(winW) / winH;
    float top = 0.1f * std::tan(fov * PI / 360.0f);
    float right = top * aspect;
    glFrustum(-right, right, -top, top, 0.1f, 1000.0f);

    glMatrixMode(GL_MODELVIEW);
}

static void reshape(int width, int height)
{
    if (height == 0) height = 1;
    winW = width;
    winH = height;
    glViewport(0, 0, width, height);
    applyProjection();
}

static void zoom(float delta)
{
    fov += delta;
    if (fov < 20.0f) fov = 20.0f;      // zoom maximum
    if (fov > 90.0f) fov = 90.0f;      // dézoom maximum
    applyProjection();
    glutPostRedisplay();
}

static void mouse(int button, int state, int x, int y)
{
    if (state != GLUT_DOWN) return;

    if (button == 3) zoom(-3.0f);    // molette vers le haut : zoom avant
    if (button == 4) zoom(3.0f);     // molette vers le bas : zoom arrière
}

static void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    camera.applyView();

    drawSkybox();
    drawOrbits();
    drawSun();
    drawPlanets();

    glutSwapBuffers();
}

static void update(int value)
{
    if (!paused)
        updatePlanets(timeScale);

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

static void keyboard(unsigned char key, int mouseX, int mouseY)
{
    // Maintenir MAJ = déplacement 3 fois plus rapide
    float boost = (glutGetModifiers() & GLUT_ACTIVE_SHIFT) ? 3.0f : 1.0f;

    switch (key)
    {
        // Déplacement (clavier AZERTY)
        case 'z': case 'Z': camera.moveForward(1.0f * boost);  break;
        case 's': case 'S': camera.moveForward(-1.0f * boost); break;
        case 'q': case 'Q': camera.moveRight(-1.0f * boost);   break;
        case 'd': case 'D': camera.moveRight(1.0f * boost);    break;
        case 'e': case 'E': camera.moveUp(1.0f * boost);       break;
        case 'a': case 'A': camera.moveUp(-1.0f * boost);      break;

        // Remet la caméra au départ
        case 'r': case 'R': camera.reset(); break;

        // Pause / reprise
        case ' ': paused = !paused; break;

        // Vitesse de la simulation
        case '+': timeScale *= 1.25f; break;
        case '-': timeScale /= 1.25f; break;

        case 27:
            std::exit(EXIT_SUCCESS);
            break;
    }

    glutPostRedisplay();
}

static void specialKeyboard(int key, int mouseX, int mouseY)
{
    switch (key)
    {
        case GLUT_KEY_LEFT:      camera.rotateYaw(-3.0f);   break;
        case GLUT_KEY_RIGHT:     camera.rotateYaw(3.0f);    break;
        case GLUT_KEY_UP:        camera.rotatePitch(3.0f);  break;
        case GLUT_KEY_DOWN:      camera.rotatePitch(-3.0f); break;
        case GLUT_KEY_PAGE_UP:   zoom(-3.0f);               break;   // zoom avant
        case GLUT_KEY_PAGE_DOWN: zoom(3.0f);                break;   // zoom arrière
    }
    glutPostRedisplay();
}

void mySolarSystem(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(winW, winH);
    glutInitWindowPosition(100, 50);
    glutCreateWindow("Solar System Simulation");

    initOpenGL();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeyboard);
    glutMouseFunc(mouse);
    glutTimerFunc(16, update, 0);

    glutMainLoop();
}