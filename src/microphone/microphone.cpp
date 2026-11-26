/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    microphone.cpp
 *  @brief   Microphone MAX9814 : démarrer la musique en tapant des mains.
 *
 *  @details Code des fonctions déclarées dans microphone.h.
 *           Chaque fonction du .h doit être écrite ici, avec exactement la même
 *           signature. Les explications (paramètres, retour) sont dans le .h.
 *
 *  @author  Yassine Ennaji
 *  @date    2026-11-13
 * ============================================================================
 */

#include <Arduino.h>
#include "microphone/microphone.h"

// Variables globales
bool microActif = true;
unsigned long dernierClap = 0;


// Initialise le microphone
void ActiverMicro() {
pinMode(BROCHE_MICRO, INPUT);
}


// Mesure le niveau sonore
int lireNiveauSonore() {

if (!microActif) {
return 0;
}

int minimum = 1023;
int maximum = 0;

unsigned long debut = millis();

while (millis() - debut < FENETRE_MESURE_MS) {

int valeur = analogRead(BROCHE_MICRO);

if (valeur < minimum) {
minimum = valeur;
}

if (valeur > maximum) {
maximum = valeur;
}
}

return maximum - minimum;
}


// Détecte un claquement de mains
bool ClapDetecte() {

if (!microActif) {
return false;
}

int niveau = lireNiveauSonore();

if (niveau >= SEUIL_CLAP) {

if (dernierClap == 0 ||
millis() - dernierClap >= DELAI_ENTRE_CLAPS_MS) {

dernierClap = millis();
return true;
}
}

return false;
}


// Active ou désactive le microphone
void ActiverMicro(bool actif) {
microActif = actif;
}
