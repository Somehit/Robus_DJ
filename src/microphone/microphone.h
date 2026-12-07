
/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    microphone.h
 *  @brief   Microphone MAX9814 : démarrer la musique en tapant des mains.
 *
 *  Tâches :
 *    F1 Installation d'un microphone MAX9814
 *    F2 Détecter le son ambiant et démarrer la musique quand on tape des mains
 *
 *  @author  Yassine Ennaji
 *  @date    2026-11-13
 * ============================================================================
 */

#ifndef MICROPHONE_H
#define MICROPHONE_H

#include <Arduino.h>

void MicroInit();
void ActiverMicro(bool etat);
bool ClapDetecte();
int lireNiveauSonore();

#endif
