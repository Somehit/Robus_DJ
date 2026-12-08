/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    bras-robotique.h
 *  @brief   Commande des bras du robot (servomoteurs sur carte PCA9685).
 *
 *  Tâches :
 *    A4 Mouvement de bras 1
 *    A5 Mouvement de bras 2
 *    A6 Mouvement de bras 3
 *    A7 Tenir la télécommande dans les mains
 *
 *  @author  Samit Adelyar
 *  @date    2026-11-13
 * ============================================================================
 */

#ifndef BRAS_ROBOTIQUE_H
#define BRAS_ROBOTIQUE_H

#include <config.h>
#include <Adafruit_PWMServoDriver.h>

// Carte PCA9685 (I2C)
const uint8_t ADRESSE_PCA9685 = 0x40;
const uint8_t FREQUENCE_SERVO_HZ = 50;

// Calibration des servos (à mesurer)
const uint16_t IMPULSION_MIN = 150; // 0 degré
const uint16_t IMPULSION_MAX = 600; // 180 degrés

// Angles en degrés
const uint8_t ANGLE_MIN = 0;
const uint8_t ANGLE_MAX = 180;
const uint8_t ANGLE_REPOS = 90;
const uint8_t ANGLE_TENIR_TELECOMMANDE = 45; // à ajuster

const unsigned long DELAI_PAR_DEGRE_MS = 5;
const uint8_t NB_MOUVEMENTS_BRAS = 3;

// Geste 6-7 : les épaules alternent entre ces deux angles (à ajuster sur le robot)
const uint8_t ANGLE_67_HAUT = 130;
const uint8_t ANGLE_67_BAS = 50;
const unsigned long DELAI_67_MS = 150;        // temps pour que le servo arrive
const unsigned long DUREE_SPAM_67_MS = 60000; // spam du bumper arrière : 1 minute

// Les servos du côté droit sont montés en miroir de ceux de gauche : pour le
// même geste, ils doivent tourner dans l'autre sens (angle -> 180 - angle).
// Mettre à false si les deux côtés tournent dans le même sens.
const bool COTE_DROIT_INVERSE = true;

/** @brief Servos des bras. La valeur est le canal sur la carte PCA9685. */
enum ServoBras : uint8_t
{
    EPAULE_GAUCHE = 0,
    COUDE_GAUCHE = 1,
    EPAULE_DROITE = 2,
    COUDE_DROIT = 3,
    NB_SERVOS_BRAS = 4
};

extern Adafruit_PWMServoDriver pca9685;
extern uint8_t anglesActuels[NB_SERVOS_BRAS]; // dernier angle de chaque servo

/** @brief Démarre la carte PCA9685 et place les bras au repos. */
void BrasInit();

/**
 * @brief Envoie un servo à un angle.
 * @param servo Servo à bouger.
 * @param angle Angle en degrés (0 à 180).
 */
void BougerServo(ServoBras servo, uint8_t angle);

/**
 * @brief Amène un servo à un angle doucement (bloquante).
 * @param servo Servo à bouger.
 * @param angle Angle final en degrés (0 à 180).
 */
void BougerServoDoucement(ServoBras servo, uint8_t angle);

/** @brief Replace tous les servos à ANGLE_REPOS. */
void BrasAuRepos();

/**
 * @brief Amène les 4 servos à une position en même temps, doucement (bloquante).
 *        Les angles du côté droit sont donnés comme pour le côté gauche :
 *        l'effet miroir (COTE_DROIT_INVERSE) est appliqué automatiquement.
 * @param epauleGauche Angle de l'épaule gauche (0 à 180).
 * @param coudeGauche  Angle du coude gauche (0 à 180).
 * @param epauleDroite Angle de l'épaule droite (0 à 180).
 * @param coudeDroit   Angle du coude droit (0 à 180).
 */
void PositionBras(uint8_t epauleGauche, uint8_t coudeGauche,
                  uint8_t epauleDroite, uint8_t coudeDroit);

/** @brief Mouvement de bras 1 (A4). */
void MouvementBras1();

/** @brief Mouvement de bras 2 (A5). */
void MouvementBras2();

/** @brief Mouvement de bras 3 (A6). */
void MouvementBras3();

/**
 * @brief Lance un mouvement de bras selon son numéro.
 * @param numero Numéro du mouvement (1 à NB_MOUVEMENTS_BRAS).
 */
void LancerMouvementBras(uint8_t numero);

/** @brief Place les mains pour tenir la télécommande (A7). */
void TenirTelecommande();

/** @brief Relâche la télécommande et retourne au repos. */
void LacherTelecommande();

/**
 * @brief Une moitié du geste 6-7 : un bras en haut, l'autre en bas.
 *        Bouge les épaules d'un coup (ne bloque pas) : attendre DELAI_67_MS
 *        avant la pose suivante pour que les servos aient le temps d'arriver.
 * @param gaucheEnHaut true : bras gauche en haut, false : bras droit en haut.
 */
void Pose67(bool gaucheEnHaut);

/**
 * @brief Fait le plus de 6-7 possible pendant une durée (bloquante).
 * @param dureeMs Durée en millisecondes (ex. DUREE_SPAM_67_MS).
 * @return Nombre de 6-7 faits.
 */
uint16_t Spam67(unsigned long dureeMs);

#endif
