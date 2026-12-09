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

const uint8_t NB_MUSIQUES = 32; // nombre de fichiers sur la carte SD (B6)
// Les chansons sont numérotées de 0 à NB_MUSIQUES - 1 (même numérotation que
// la télécommande). 0xFF = aucune chanson (0 est déjà « Ca m'enerve »).
const uint8_t AUCUNE_MUSIQUE = 0xFF;

// Volume en pourcentage
const uint8_t VOLUME_MIN = 0;
const uint8_t VOLUME_MAX = 100;
const uint8_t VOLUME_DEFAUT = 50;
const uint8_t PAS_VOLUME = 10;

extern uint8_t musiqueActuelle; // 0 à NB_MUSIQUES - 1, ou AUCUNE_MUSIQUE
extern uint8_t volumeActuel;
extern bool musiqueEnCours;

/** @brief Démarre le lecteur MP3 et règle le volume à VOLUME_DEFAUT. */
void MusiqueInit();

/**
 * @brief Fait jouer une piste (B3).
 * @param numero Numéro de la piste (0 à NB_MUSIQUES - 1).
 */
void JouerMusique(uint8_t numero);

/** @brief Arrête la musique en cours. */
void ArreterMusique();

/**
 * @brief Fait jouer une piste au hasard, sans répétition (B5).
 * @return Numéro de la piste choisie.
 */
uint8_t JouerMusiqueAuHasard();

/**
 * @brief Passe à la piste suivante et la fait jouer (B7).
 *        Après la dernière, revient à la première.
 * @return Numéro de la nouvelle piste.
 */
uint8_t MusiqueSuivante();

/**
 * @brief Revient à la piste précédente et la fait jouer (B7).
 *        Avant la première, va à la dernière.
 * @return Numéro de la nouvelle piste.
 */
uint8_t MusiquePrecedente();

/**
 * @brief Indique si la piste en cours vient de se terminer.
 * @return true si la piste vient de finir.
 */
bool MusiqueTerminee();

/**
 * @brief Donne le titre d'une piste.
 * @param numero Numéro de la piste (0 à NB_MUSIQUES - 1).
 * @return Titre de la piste, ou "" si le numéro est invalide.
 */
const char *TitreMusique(uint8_t numero);

/**
 * @brief Règle le volume (B4).
 * @param pourcentage Volume voulu (0 à 100).
 */
void ReglerVolume(uint8_t pourcentage);

/**
 * @brief Monte le volume de PAS_VOLUME (B4).
 * @return Nouveau volume en pourcentage.
 */
uint8_t MonterVolume();

/**
 * @brief Baisse le volume de PAS_VOLUME (B4).
 * @return Nouveau volume en pourcentage.
 */
uint8_t BaisserVolume();


/** @brief Met la musique en pause (ReprendreMusique() pour continuer). */
void PauseMusique();

/** @brief Reprend la musique en pause (si rien n'a joué : une chanson au hasard). */
void ReprendreMusique();

/**
 * @brief Envoie un volume au lecteur MP3 et le garde dans volumeActuel.
 * @param Pourcentage Volume voulu (0 à 100, limité à 100 si plus grand).
 */
void ModifierVolume(uint8_t Pourcentage);

/**
 * @brief Indique si une musique joue en ce moment.
 * @details Lit aussi le message « piste terminée » du DFPlayer, sans bloquer.
 *          À appeler souvent (dans loop()) pour que l'état reste à jour.
 * @return true si une musique joue, false si elle est en pause, arrêtée ou finie.
 */
bool MusiqueJoue();
#endif
