#include "skybox.h"
#include "texture.h"
#include <GL/glut.h>
#include <GL/glu.h>

static GLuint skyTexture = 0;
static GLUquadric* skyQuad = nullptr;

void initSkybox(const char* path)
{
    skyTexture = loadTexture(path);
    skyQuad = gluNewQuadric();
    gluQuadricTexture(skyQuad, GL_TRUE);
    gluQuadricOrientation(skyQuad, GLU_INSIDE);
}

void drawSkybox()
{
    if (skyTexture == 0) return;

    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
    glPushMatrix();

    float m[16];
    glGetFloatv(GL_MODELVIEW_MATRIX, m);
    m[12] = m[13] = m[14] = 0.0f;          // supprime la translation de la caméra
    glLoadMatrixf(m);

    glDisable(GL_LIGHTING);
    glDepthMask(GL_FALSE);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, skyTexture);
    glColor3f(1.0f, 1.0f, 1.0f);

    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    gluSphere(skyQuad, 500.0, 60, 60);

    glPopMatrix();
    glPopAttrib();
}