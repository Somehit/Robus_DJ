/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    bras-robotique.h
 *  @brief   Commande des bras du robot (servomoteurs sur carte PCA9685).
 *           Tâches A4, A5, A6 : mouvements de bras.
 *  @author  Samit Adelyar
 *  @date    2026-11-13
 * ============================================================================
 */

#ifndef BRAS_ROBOTIQUE_H
#define BRAS_ROBOTIQUE_H

#include <config.h>
#include <Adafruit_PWMServoDriver.h>

// Carte PCA9685 : 0x41 (pont A0 soudé), car 0x40 est pris par l'INA219 de l'Arduino-X
const uint8_t ADRESSE_PCA9685 = 0x41;
const uint8_t FREQUENCE_SERVO_HZ = 50;

// ---------------------------------------------------------------------------
//  Calibration (réglée sur le robot : ne pas changer sans recoller les bras)
// ---------------------------------------------------------------------------

// Impulsions en pas de la PCA9685 (~4,9 µs/pas) pour 0° et 180°
const uint16_t IMPULSION_MIN = 110;        // épaules : ~0,54 à ~2,44 ms
const uint16_t IMPULSION_MAX = 500;
const uint16_t IMPULSION_COUDE_MIN = 150;  // coudes : collés avec cette plage
const uint16_t IMPULSION_COUDE_MAX = 600;

const uint8_t ANGLE_MIN = 0;
const uint8_t ANGLE_MAX = 180;

// Repos : épaules en bas, coudes au centre de leur plage
const uint8_t ANGLE_REPOS_EPAULE = 0;
const uint8_t ANGLE_REPOS_COUDE = 90;

// Les coudes ne bougent jamais de plus de ±AMPLITUDE_MAX_COUDE autour du repos
const uint8_t AMPLITUDE_MAX_COUDE = 15;
const uint8_t ANGLE_COUDE_MIN = ANGLE_REPOS_COUDE - AMPLITUDE_MAX_COUDE;  // 75 = le plus ouvert
const uint8_t ANGLE_COUDE_MAX = ANGLE_REPOS_COUDE + AMPLITUDE_MAX_COUDE;  // 105 = le plus serré

// Vraie plage du coude droit (angle avant miroir) : les poses 75..105 y sont converties
const uint8_t ANGLE_COUDE_DROIT_REPOS = 43;
const uint8_t ANGLE_COUDE_DROIT_MIN = ANGLE_COUDE_DROIT_REPOS - AMPLITUDE_MAX_COUDE;  // 28
const uint8_t ANGLE_COUDE_DROIT_MAX = ANGLE_COUDE_DROIT_REPOS + AMPLITUDE_MAX_COUDE;  // 58
const bool COUDE_DROIT_SENS_INVERSE = true;  // son sens de mouvement est inversé

// Correction ajoutée à l'angle de chaque servo (+ = plus haut, - = plus bas)
const int8_t CORRECTION_EPAULE_GAUCHE = 0;
const int8_t CORRECTION_COUDE_GAUCHE  = -5;
const int8_t CORRECTION_EPAULE_DROITE = 0;
const int8_t CORRECTION_COUDE_DROIT   = 0;

// Plus bas angle que les deux épaules atteignent ensemble (selon les corrections)
const uint8_t ANGLE_EPAULE_PLANCHER =
    max(0, max(-CORRECTION_EPAULE_GAUCHE, -CORRECTION_EPAULE_DROITE));
const uint8_t RELEVE_PLANCHER_EPAULE_DROITE = 0;

// Côté droit monté en miroir : même geste = angle inversé (180 - angle)
const bool COTE_DROIT_INVERSE = true;

// ---------------------------------------------------------------------------
//  Vitesse et danses
// ---------------------------------------------------------------------------

const unsigned long DELAI_PAR_DEGRE_MS = 5;  // à la vitesse 1.0
const float VITESSE_NORMALE = 1.0f;          // 2.0 = 2x plus vite, 0.5 = 2x plus lent

const uint8_t NB_MOUVEMENTS_BRAS = 6;
const uint8_t DANSE_BRAS_LEVES = 1;  // A4 : bras levés, coudes qui battent
const uint8_t DANSE_VAGUE      = 2;  // A5 : vague
const uint8_t DANSE_DJ         = 3;  // A6 : DJ, bras droit qui scratche
const uint8_t DANSE_OISEAU     = 4;  // les épaules battent des ailes
const uint8_t DANSE_REVERSE_67 = 5;  // 6-7 avec les bras levés
const uint8_t DANSE_67         = 6;  // 6-7 normal pendant DUREE_DANSE_67_MS

const uint8_t ANGLE_OISEAU_EPAULE = 90;
const uint8_t AMPLITUDE_OISEAU = 15;
const uint8_t ANGLE_EPAULE_HAUT_MAX = 180;  // reverse 6-7 : baisser si un bras touche

// 6-7 : épaules en bas, les avant-bras alternent entre HAUT et BAS
const uint8_t ANGLE_67_EPAULE = 0;
const uint8_t ANGLE_67_COUDE_HAUT = 102;
const uint8_t ANGLE_67_COUDE_BAS = 83;
const uint8_t ANGLE_67_COUDE_BAS_DROIT = ANGLE_67_COUDE_BAS;
const unsigned long DELAI_67_MS = 150;          // durée d'un geste du 6-7  
const unsigned long DUREE_DANSE_67_MS = 10000;  // 6-7 dans les chorégraphies
const unsigned long DUREE_SPAM_67_MS = 10000;   // 6-7 du pare-chocs arrière

/** @brief Servos des bras (index des tableaux). */
enum ServoBras : uint8_t
{
    COUDE_GAUCHE = 0,
    EPAULE_GAUCHE = 1,
    EPAULE_DROITE = 2,
    COUDE_DROIT = 3,
    NB_SERVOS_BRAS = 4
};

/** @brief Canal PCA9685 de chaque servo (ordre de ServoBras). */
const uint8_t CANAL_SERVO[NB_SERVOS_BRAS] = {2, 1, 0, 15};

extern Adafruit_PWMServoDriver pca9685;
extern uint8_t anglesActuels[NB_SERVOS_BRAS];  // dernier angle brut envoyé
extern float vitesseBras;                      // vitesse des danses (1.0 = normal)

/** @brief Une pose des 4 servos (angles vus « côté gauche », miroir appliqué). */
struct PoseBras {
    uint8_t epauleGauche, coudeGauche, epauleDroite, coudeDroit;
};

/** @brief Une danse : des poses répétées nbTours fois (ou pendant dureeMs), puis repos. */
struct DanseBras {
    const PoseBras *poses;
    uint8_t nbPoses;
    uint8_t nbTours;
    unsigned long dureeMs;  // > 0 : durée au lieu du nombre de tours
};

/** @brief Démarre la carte PCA9685 et place les bras au repos. */
void BrasInit(float facteurVitesse = VITESSE_NORMALE);

/** @brief Angle de pose -> angle brut du servo (plage, correction, miroir, limites). */
uint8_t AngleServo(ServoBras servo, uint8_t anglePose);

/** @brief Envoie un angle brut à un servo, tout de suite (limites des coudes appliquées). */
void BougerServo(ServoBras servo, uint8_t angle);

/** @brief Replace les bras au repos (bloquant, mouvement doux). */
void BrasAuRepos(float facteurVitesse = VITESSE_NORMALE);

/** @brief Amène les 4 servos à une pose ensemble (bloquant, mouvement doux). */
void PositionBras(uint8_t epauleGauche, uint8_t coudeGauche,
                  uint8_t epauleDroite, uint8_t coudeDroit,
                  float facteurVitesse = VITESSE_NORMALE);

/** @brief Démarre une danse (1 à NB_MOUVEMENTS_BRAS) sans bloquer. */
void DemarrerDanseBras(uint8_t numero);

/** @brief Démarre une danse au hasard (shuffle, jamais deux fois la même de suite). */
uint8_t DemarrerDanseBrasAuHasard();

/** @brief Fait avancer la danse en cours. À appeler souvent. @return true si une danse est en cours. */
bool ActualiserBras(float facteurVitesse = VITESSE_NORMALE);

/** @brief true si une danse de bras est en cours. */
bool BrasEnDanse();

/** @brief Coupe la danse en cours (les servos restent où ils sont). */
void ArreterDanseBras();

/** @brief Fait une danse en entier (bloquant). */
void LancerMouvementBras(uint8_t numero, float facteurVitesse = VITESSE_NORMALE);

void MouvementBras1(float facteurVitesse = VITESSE_NORMALE);  // A4 : bras levés
void MouvementBras2(float facteurVitesse = VITESSE_NORMALE);  // A5 : vague
void MouvementBras3(float facteurVitesse = VITESSE_NORMALE);  // A6 : DJ
void DanseOiseau(float facteurVitesse = VITESSE_NORMALE);     // oiseau
void Reverse67(float facteurVitesse = VITESSE_NORMALE);       // 6-7 bras levés
void Danse67(float facteurVitesse = VITESSE_NORMALE);         // 6-7 pendant 10 s

/** @brief Moitié du 6-7, d'un coup (coupe la danse en cours). */
void Pose67(bool gaucheEnHaut);

/** @brief 6-7 en boucle pendant dureeMs (bloquant), puis repos. @return nombre de 6-7. */
uint16_t Spam67(unsigned long dureeMs, float facteurVitesse = VITESSE_NORMALE);

#endif
