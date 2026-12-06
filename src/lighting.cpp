#include "lighting.h"
#include <GL/glut.h>

void initLighting()
{
    glEnable(GL_LIGHT0);

    GLfloat ambient[]  = { 0.0f, 0.0f, 0.0f, 1.0f };
    GLfloat diffuse[]  = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT,  ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular);

    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);

    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_COLOR_MATERIAL);
}

void setSunLight()
{
    GLfloat position[] = { 0.0f, 0.0f, 0.0f, 1.0f };   // centre du Soleil
    glLightfv(GL_LIGHT0, GL_POSITION, position);
}

void setPlanetAmbient(float level)
{
    GLfloat a[] = { level, level, level, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, a);
}

void setPlanetMaterial(float shininess)
{
    float s = (shininess > 0.0f) ? 0.4f : 0.0f;
    GLfloat specular[] = { s, s, s, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);
}
