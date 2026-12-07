/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    main.cpp
 *  @brief   Point d'entrée du robot : setup() et loop().
 *
 *  @details Le main est volontairement VIDE pour l'instant. La boucle principale
 *           (tâche J3) appellera les fonctions des modules inclus ci-dessous.
 *
 *           Tâche (Google Sheets) :
 *             J3 (P0) Coder la boucle principale
 *
 *  @author  Harjot Singh Dragneer
 *  @date    2026-11-13
 * ============================================================================
 */
#include <Arduino.h>

#include <microphone/microphone.h>
#include <musique/musique.h>

// =================================================
// INITIALISATION
// =================================================

void setup()
{
    Serial.begin(9600);

    delay(500);

    Serial.println("==========================");
    Serial.println("        ROBUS DJ");
    Serial.println("==========================");

    randomSeed(analogRead(A15));

    MicroInit();

    ActiverMicro(true);

    MusiqueInit();

    Serial.println("==========================");
    Serial.println("Robot pret !");
    Serial.println("En attente d'un claquement...");
}

// =================================================
// BOUCLE PRINCIPALE
// =================================================

void loop()
{
    if (ClapDetecte())
    {
        Serial.println("CLAP DETECTE !");

        if (!musiqueEnCours)
        {
            Serial.println("Lancement musique");
            JouerMusiqueAuHasard();
        }
        else
        {
            Serial.println("Changement de musique");
            JouerMusiqueAuHasard();
        }
    }
}
