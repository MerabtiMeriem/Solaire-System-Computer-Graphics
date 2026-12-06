#pragma once

void initLighting();                       // une fois
void setSunLight();                        // position de la lumière (matrice = caméra seule)
void setPlanetAmbient(float level);        // lumière de fond de CETTE planète
void setPlanetMaterial(float shininess);   // 0 = mat, 10 à 128 = brillant