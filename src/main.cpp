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

#include <config.h>
#include <bras-robotique/bras-robotique.h>
#include <ecran-lcd/ecran-lcd.h>
#include <lumiere-disco/lumiere-disco.h>
#include <microphone/microphone.h>
#include <mouvement/mouvement.h>
#include <musique/musique.h>
#include <securite/securite.h>
#include <telecommande/telecommande.h>



void setup()
{
    Serial.begin(115200);

    BoardInit();

    MusiqueInit();

    JouerMusique(); 

}

void loop()
{

}


/*void setup()
{
    Serial.begin(115200);

    BoardInit();

    musiqueActuelle = 0;
    MusiqueInit();

    JouerMusique();
}
void loop()
{
    ActualiserMusique();
    LireCommandeESP32();
}*/