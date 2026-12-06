#include "planet.h"
#include "texture.h"
#include "lighting.h"
#include <GL/glu.h>
#include <cmath>

static const float PI = 3.14159265f;

static GLUquadric* quad = nullptr;
static GLuint sunTexture = 0;
static float sunRotation = 0.0f;

// nom, rayon, distance, orbite, spin, couleur, texture, ambiante, brillance, anneau
static Planet planets[8] = {
    {"Mercure", 0.25f,  3.0f, 4.0f,  1.0f, {0.6f,0.6f,0.6f}, "assets/texture/mercury.jpg",       0.25f,  0.0f, false},
    {"Venus",   0.40f,  4.0f, 2.5f, -0.5f, {0.9f,0.6f,0.2f}, "assets/texture/venus.jpg",         0.25f,  0.0f, false},
    {"Terre",   0.45f,  5.5f, 2.0f,  5.0f, {0.1f,0.3f,0.9f}, "assets/texture/earth_daymap.jpg",  0.04f, 40.0f, false},
    {"Mars",    0.35f,  7.0f, 1.5f,  4.8f, {0.9f,0.2f,0.1f}, "assets/texture/mars.jpg",          0.25f,  0.0f, false},
    {"Jupiter", 1.00f, 10.0f, 0.8f, 10.0f, {0.8f,0.6f,0.4f}, "assets/texture/jupiter.jpg",       0.25f,  0.0f, false},
    {"Saturne", 0.85f, 13.0f, 0.6f,  9.0f, {0.8f,0.7f,0.5f}, "assets/texture/saturn.jpg",        0.25f,  0.0f, true },
    {"Uranus",  0.65f, 15.5f, 0.4f, -6.0f, {0.3f,0.8f,0.9f}, "assets/texture/uranus.jpg",        0.25f,  0.0f, false},
    {"Neptune", 0.60f, 17.5f, 0.3f,  6.5f, {0.1f,0.2f,0.8f}, "assets/texture/neptune.jpg",       0.25f,  0.0f, false},
};

static void drawTexturedSphere(float radius, GLuint texture, const float color[3])
{
    if (texture != 0)
    {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texture);
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    else
    {
        glDisable(GL_TEXTURE_2D);
        glColor3fv(color);
    }

    glPushMatrix();
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluSphere(quad, radius, 50, 50);
    glPopMatrix();

    glDisable(GL_TEXTURE_2D);
}

static void drawRing(float planetRadius)
{
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.75f, 0.65f, 0.45f);

    glPushMatrix();
    glRotatef(27.0f, 0.0f, 0.0f, 1.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluDisk(quad, planetRadius * 1.3f, planetRadius * 2.2f, 60, 1);
    glPopMatrix();
}

void initPlanets()
{
    quad = gluNewQuadric();
    gluQuadricTexture(quad, GL_TRUE);
    gluQuadricNormals(quad, GLU_SMOOTH);

    sunTexture = loadTexture("assets/texture/2k_sun.jpg");
    for (Planet& p : planets)
        p.texture = loadTexture(p.texturePath);
}

void updatePlanets(float timeScale)
{
    sunRotation = std::fmod(sunRotation + 0.2f * timeScale, 360.0f);

    for (Planet& p : planets)
    {
        p.angle = std::fmod(p.angle + p.orbitSpeed * timeScale, 360.0f);
        p.spin  = std::fmod(p.spin  + p.spinSpeed  * timeScale, 360.0f);
    }
}

void drawOrbits()
{
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.35f, 0.35f, 0.35f);

    for (const Planet& p : planets)
    {
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 100; i++)
        {
            float a = 2.0f * PI * i / 100.0f;
            glVertex3f(p.distance * std::cos(a), 0.0f, p.distance * std::sin(a));
        }
        glEnd();
    }
}

void drawSun()
{
    glPushMatrix();
    glRotatef(sunRotation, 0.0f, 1.0f, 0.0f);

    float sunColor[3] = { 1.0f, 0.65f, 0.05f };
    drawTexturedSphere(2.0f, sunTexture, sunColor);

    glPopMatrix();
}

void drawPlanets()
{
    setSunLight();                 // matrice = caméra seule : (0,0,0) = Soleil
    glEnable(GL_LIGHTING);

    for (const Planet& p : planets)
    {
        glPushMatrix();

        glRotatef(p.angle, 0.0f, 1.0f, 0.0f);
        glTranslatef(p.distance, 0.0f, 0.0f);

        setPlanetAmbient(p.ambient);
        setPlanetMaterial(p.shininess);

        if (p.hasRing)
            drawRing(p.radius);

        glRotatef(p.spin, 0.0f, 1.0f, 0.0f);
        drawTexturedSphere(p.radius, p.texture, p.color);

        glPopMatrix();
    }

    glDisable(GL_LIGHTING);
}