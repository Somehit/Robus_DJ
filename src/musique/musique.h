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

#include <Arduino.h>

#define NB_MUSIQUES 32
#define AUCUNE_MUSIQUE 255

#define VOLUME_MAX 30

extern uint8_t musiqueActuelle;
extern bool musiqueEnCours;

void MusiqueInit();

uint8_t JouerMusiqueAuHasard();

void JouerMusique(uint8_t numero);

void ArreterMusique();

void PauseMusique();

void ReprendreMusique();

#endif
