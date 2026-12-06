#pragma once
#include <GL/glut.h>

struct Planet
{
    const char* name;
    float radius;
    float distance;        // distance au Soleil
    float orbitSpeed;      // degrés par image
    float spinSpeed;       // rotation propre, degrés par image
    float color[3];        // couleur de secours
    const char* texturePath;
    float ambient;         // lumière de fond : petit = nuit bien noire
    float shininess;       // 0 = mat
    bool  hasRing;

    GLuint texture;        // remplis par initPlanets()
    float angle;           // position sur l'orbite
    float spin;            // rotation propre actuelle
};

void initPlanets();                    // après glutCreateWindow
void updatePlanets(float timeScale);   // une fois par image d'animation
void drawOrbits();
void drawSun();
void drawPlanets();