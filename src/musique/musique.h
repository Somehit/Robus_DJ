/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    musique.h
 *  @brief   Lecture de la musique (lecteur MP3 + enceinte).
 *
 *  Tâches :
 *    B3 Faire jouer de la musique depuis le stockage
 *    B4 Changement de volume
 *    B5 Changement de musique (au hasard, sans répétition)
 *    B6 Sélectionner les musiques pour la carte SD
 *    B7 Next song / previous song
 *
 *  @author  Jérémy Drouin, Yassine Ennaji (B6)
 *  @date    2026-11-13
 * ============================================================================
 */

#ifndef MUSIQUE_H
#define MUSIQUE_H
#include <config.h>

// ============================================================================
// Broches des boutons
// ============================================================================

constexpr uint8_t PIN_BOUTON_SUIVANT = 22;
constexpr uint8_t PIN_BOUTON_PRECEDENT = 23;
constexpr uint8_t PIN_BOUTON_PLAY_PAUSE = 24;
constexpr uint8_t PIN_BOUTON_VOLUME_PLUS = 25;
constexpr uint8_t PIN_BOUTON_VOLUME_MOINS = 26;

// Commandes ESP32 -> Mega
constexpr int CMD_PLAY_PAUSE         = 1000;
constexpr int CMD_MUSIQUE_SUIVANTE   = 2000;
constexpr int CMD_MUSIQUE_PRECEDENTE = 3000;
constexpr int CMD_MODE_MANUEL        = 4000;
constexpr int CMD_MODE_AUTO          = 5000;
constexpr int CMD_VOLUME_PLUS        = 6000;
constexpr int CMD_VOLUME_MOINS       = 7000;

constexpr uint8_t NB_MUSIQUES = 32;
constexpr uint8_t AUCUNE_MUSIQUE = 255;

// Volume en pourcentage
const uint8_t VOLUME_MIN = 0;
const uint8_t VOLUME_MAX = 30;
const uint8_t VOLUME_DEFAUT = 20;
const uint8_t PAS_VOLUME = 10;

extern const char *const TITRES_MUSIQUES[NB_MUSIQUES]; // 20 caractères max

// Variables externes
extern uint8_t musiqueActuelle; // 1 à NB_MUSIQUES, ou AUCUNE_MUSIQUE
extern uint8_t volumeActuel;
extern bool musiqueEnCours;

// Initialisation
void MusiqueInit();

// Lecture MP3
void JouerMusique();
void PauseMusique();
void ReprendreMusique();
void ArreterMusique();

// Navigation
void MusiqueSuivante();
void MusiquePrecedente();

// Volume
void ModifierVolume(uint8_t nouveauVolume);

// Interface LCD
const char* ObtenirTitreMusique();
uint8_t ObtenirNumeroPiste();

// Boutons
void ActualiserMusique();

// Communication ESP32
void LireCommandeESP32();

#endif