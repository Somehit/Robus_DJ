/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    musique.cpp
 *  @brief   Lecture de la musique (lecteur MP3 + enceinte).
 *
 *  @details Code des fonctions déclarées dans musique.h.
 *           Chaque fonction du .h doit être écrite ici, avec exactement la même
 *           signature. Les explications (paramètres, retour) sont dans le .h.
 *
 *  @author  Jérémy Drouin (B3, B4, B5, B7), Yassine Ennaji (B6)
 *  @date    2026-11-13
 * ============================================================================
 */

#include <Arduino.h>
#include <musique/musique.h>
#include <DFRobotDFPlayerMini.h>

// =================================================
// LECTEUR MP3
// =================================================

DFRobotDFPlayerMini mp3;

bool lecteurDisponible = false;

// =================================================
// VARIABLES
// =================================================

uint8_t musiqueActuelle = AUCUNE_MUSIQUE;

bool musiqueEnCours = false;

uint8_t dernierePiste = AUCUNE_MUSIQUE;

// =================================================
// PLAYLIST
// =================================================

const char* TITRES_MUSIQUES[NB_MUSIQUES] =
{
"Ca m'enerve",
"Turn Down For What",
"I Was Made For Lovin",
"Melanine",
"Get Lucky",
"California Gurls",
"Light Years",
"Into The Groove",
"Mentir",
"Under The Bridge",
"Shut Up And Drive",
"Whenever Wherever",
"No Batidao",
"One More Time",
"Passo Bem Solto",
"Free Bird",
"Immortals",
"Wonderful Time",
"Lets Do It Again",
"Alors On Danse",
"Deux Freres",
"Zipette",
"Champs Elysees",
"Cette Annee La",
"The Bad Touch",
"Lush Life",
"Womanizer",
"Easy Lover",
"I Gotta Feeling",
"I Will Survive",
"Crazy In Love",
"Watermelon Sugar"
};

// =================================================
// INITIALISATION
// =================================================

void MusiqueInit()
{
Serial1.begin(9600);

delay(2000);

Serial.println("Initialisation du DFPlayer...");

if (!mp3.begin(Serial1))
{
Serial.println("ERREUR : DFPlayer non detecte");

lecteurDisponible = false;

return;
}

lecteurDisponible = true;

mp3.volume(VOLUME_MAX);

musiqueActuelle = AUCUNE_MUSIQUE;

musiqueEnCours = false;

Serial.println("DFPlayer initialise !");
}

// =================================================
// LECTURE D'UNE PISTE
// =================================================

void JouerMusique(uint8_t numero)
{
if (!lecteurDisponible)
return;

if (numero < 1 || numero > NB_MUSIQUES)
return;

musiqueActuelle = numero;

mp3.play(numero);

musiqueEnCours = true;

Serial.print("Lecture : ");

Serial.println(TITRES_MUSIQUES[numero - 1]);
}

// =================================================
// LECTURE ALEATOIRE
// =================================================

uint8_t JouerMusiqueAuHasard()
{
if (!lecteurDisponible)
{
Serial.println("Lecteur MP3 indisponible");

return AUCUNE_MUSIQUE;
}

uint8_t piste;

do
{
piste = random(1, NB_MUSIQUES + 1);

} while (
piste == dernierePiste &&
NB_MUSIQUES > 1
);

dernierePiste = piste;

JouerMusique(piste);

Serial.print("Piste aleatoire : ");

Serial.println(piste);

return piste;
}

// =================================================
// ARRET
// =================================================

void ArreterMusique()
{
if (!lecteurDisponible)
return;

mp3.stop();

musiqueEnCours = false;

musiqueActuelle = AUCUNE_MUSIQUE;

Serial.println("Musique arretee");
}

// =================================================
// PAUSE
// =================================================

void PauseMusique()
{
if (!lecteurDisponible || !musiqueEnCours)
return;

mp3.pause();

musiqueEnCours = false;

Serial.println("Musique en pause");
}

// =================================================
// REPRISE
// =================================================

void ReprendreMusique()
{
if (!lecteurDisponible)
return;

if (musiqueActuelle == AUCUNE_MUSIQUE)
return;

mp3.start();

musiqueEnCours = true;

Serial.println("Musique reprise");
}
