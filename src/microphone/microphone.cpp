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
#include <microphone/microphone.h>

#define PIN_MICRO A3
#define SEUIL_CLAP 568
#define TEMPS_ENTRE_CLAPS 500

bool microActif = true;

unsigned long dernierClap = 0;

bool clapDejaDetecte = false;

void MicroInit()
{
    pinMode(PIN_MICRO, INPUT);

    microActif = true;

    Serial.println("Microphone initialise");
}

void ActiverMicro(bool etat)
{
    microActif = etat;
}

int lireNiveauSonore()
{
    return analogRead(PIN_MICRO);
}

bool ClapDetecte()
{
    if (!microActif)
        return false;

    int niveau = lireNiveauSonore();

    unsigned long maintenant = millis();

    // Rearmement après le claquement
    if (niveau < SEUIL_CLAP - 30)
    {
        clapDejaDetecte = false;
    }

    // Détection du claquement
    if (niveau > SEUIL_CLAP &&
        !clapDejaDetecte &&
        maintenant - dernierClap >= TEMPS_ENTRE_CLAPS)
    {
        clapDejaDetecte = true;

        dernierClap = maintenant;

        return true;
    }

    return false;
}
