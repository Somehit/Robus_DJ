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
// 0x41 et non 0x40 (adresse d'usine) : 0x40 est déjà pris par l'INA219
// (capteur de courant de la carte Arduino-X, démarré par BoardInit()).
// Sur la PCA9685, pont de soudure sur A0 pour passer à 0x41.
const uint8_t ADRESSE_PCA9685 = 0x41;
const uint8_t FREQUENCE_SERVO_HZ = 50;

// Calibration des servos (à mesurer)
// Largeur d'impulsion en pas de la PCA9685 (4096 pas sur 20 ms = ~4,9 µs/pas).
// ÉPAULES : plage standard des servos 0,5 à 2,5 ms (102 à 512), avec une marge
// pour ne pas forcer contre les butées : ~0,54 ms à ~2,44 ms.
// (102..512 faisait grésiller les épaules tout en bas.)
// 90° = (110 + 500) / 2 = 305 = ~1,5 ms, le vrai centre du servo.
const uint16_t IMPULSION_MIN = 110; // 0 degré
const uint16_t IMPULSION_MAX = 500; // 180 degrés

// COUDES : ancienne plage, gardée parce que les coudes sont collés avec elle
// (leurs angles 75..105 et 30..60 ont été réglés dessus). Ne pas changer
// sans recoller les coudes.
const uint16_t IMPULSION_COUDE_MIN = 150; // 0 degré
const uint16_t IMPULSION_COUDE_MAX = 600; // 180 degrés

// Angles en degrés
const uint8_t ANGLE_MIN = 0;
const uint8_t ANGLE_MAX = 180;

// Position de repos
const uint8_t ANGLE_REPOS_EPAULE = 0;  // bras en bas
const uint8_t ANGLE_REPOS_COUDE = 90;  // angle de pose (coude droit : donne 45, voir plus bas)

// Plage des coudes dans les POSES (chorégraphies, 6-7, repos) : 75 à 105.
// Le coude gauche utilise ces angles tels quels.
const uint8_t ANGLE_COUDE_MIN = 75;
const uint8_t ANGLE_COUDE_MAX = 105;

// Le coude droit est monté décalé : sa vraie plage est 30 à 60 (angle logique,
// avant l'effet miroir). Les angles de pose 75..105 sont convertis en 30..60
// (90 -> 45, 75 -> 30, 105 -> 60) : les chorégraphies restent les mêmes
// pour les deux bras.
const uint8_t ANGLE_COUDE_DROIT_MIN = 30;
const uint8_t ANGLE_COUDE_DROIT_MAX = 60;

// Correction de chaque servo, en degrés, ajoutée à l'angle demandé.
// Sert à compenser un bras collé avec un décalage sur l'axe.
// Mesure : demander un angle connu (ex. 110) et regarder l'angle réel.
//   réel trop HAUT de X degrés -> correction = -X
//   réel trop BAS  de X degrés -> correction = +X
// Objectif : chaque servo à ±10° de l'angle demandé.
const int8_t CORRECTION_EPAULE_GAUCHE = -10; // mesuré après recollage : 10° trop haut
const int8_t CORRECTION_COUDE_GAUCHE  = 0;
const int8_t CORRECTION_EPAULE_DROITE = -5;  // mesuré après recollage : 5° trop haut
const int8_t CORRECTION_COUDE_DROIT   = 0;

// Plus bas angle de pose que les DEUX épaules peuvent atteindre ensemble.
// Une correction négative empêche ce servo d'atteindre 0 (il bute à son
// minimum) : on arrête alors les deux épaules au même niveau, pour qu'elles
// restent synchronisées. Calculé tout seul à partir des corrections.
const uint8_t ANGLE_EPAULE_PLANCHER =
    max(0, max(-CORRECTION_EPAULE_GAUCHE, -CORRECTION_EPAULE_DROITE));

// Relève seulement le bas de l'épaule droite (ajusté à l'oeil pour qu'elle
// soit au niveau de la gauche). Ne change rien au-dessus du plancher.
const uint8_t RELEVE_PLANCHER_EPAULE_DROITE = 5;

// Vitesse des mouvements
const unsigned long DELAI_PAR_DEGRE_MS = 5; // à VITESSE_NORMALE
const float VITESSE_NORMALE = 1.0f;         // 2.0 = 2x plus vite, 0.5 = 2x plus lent

const uint8_t NB_MOUVEMENTS_BRAS = 3;

// Geste 6-7 : épaules en bas, les coudes alternent entre ces deux angles
const uint8_t ANGLE_67_EPAULE = 0;
const uint8_t ANGLE_67_COUDE_HAUT = 100;
const uint8_t ANGLE_67_COUDE_BAS = 85;   // 80 descendait trop
// Position basse du coude DROIT seulement (angle de pose, converti en 30..60 :
// 85 -> 40°, 90 -> 45°). Plus haut que le gauche : il descendait trop bas.
const uint8_t ANGLE_67_COUDE_BAS_DROIT = 90;
const unsigned long DELAI_67_MS = 150;        // temps pour que le servo arrive
const unsigned long DUREE_SPAM_67_MS = 60000; // spam du bumper arrière : 1 minute

// Les servos du côté droit sont montés en miroir de ceux de gauche : pour le
// même geste, ils doivent tourner dans l'autre sens (angle -> 180 - angle).
// Mettre à false si les deux côtés tournent dans le même sens.
const bool COTE_DROIT_INVERSE = true;

/** @brief Servos des bras (numéro du servo, utilisé comme index des tableaux). */
enum ServoBras : uint8_t
{
    COUDE_GAUCHE = 0,
    EPAULE_GAUCHE = 1,
    EPAULE_DROITE = 2,
    COUDE_DROIT = 3,
    NB_SERVOS_BRAS = 4
};

/**
 * @brief Canal de la carte PCA9685 où chaque servo est branché, dans l'ordre
 *        de l'enum ServoBras. Pour changer un branchement, changer ici seulement.
 *   - coude gauche  : canal 0
 *   - épaule gauche : canal 1 (vérifié sur le robot)
 *   - épaule droite : canal 2
 *   - coude droit   : canal 3
 */
const uint8_t CANAL_SERVO[NB_SERVOS_BRAS] = {0, 1, 2, 3};

extern Adafruit_PWMServoDriver pca9685;
extern uint8_t anglesActuels[NB_SERVOS_BRAS]; // dernier angle envoyé (brut, après miroir)

// Vitesse actuelle des danses de bras (1.0 = normal, 2.0 = 2x plus vite).
// Lue par tous les appels à ActualiserBras(vitesseBras) : la changer ici
// accélère ou ralentit la danse en cours.
extern float vitesseBras;

// false = le bras droit est ignoré par les danses et BrasAuRepos (pour tester
// un seul bras). Ses servos ne reçoivent alors aucune commande.
extern bool brasDroitActif;

/** @brief Une pose des 4 servos (angles vus « côté gauche », miroir appliqué). */
struct PoseBras {
    uint8_t epauleGauche, coudeGauche, epauleDroite, coudeDroit;
};

/** @brief Une danse : des poses répétées nbTours fois, puis retour au repos. */
struct DanseBras {
    const PoseBras *poses;
    uint8_t nbPoses;
    uint8_t nbTours;
};

/**
 * @brief Démarre la carte PCA9685 et place les bras au repos.
 * @param facteurVitesse Vitesse du retour au repos : 1.0 = normal,
 *                       0.5 = 2x plus lent, 0.1 = 10x plus lent.
 * @param allerAuRepos   false : démarre la carte et tient les servos là où
 *                       ils sont, sans aller au repos.
 */
void BrasInit(float facteurVitesse = VITESSE_NORMALE, bool allerAuRepos = true);

/** @brief Affiche, pour chaque servo, l'angle demandé et l'angle envoyé au servo. */
void AfficherAnglesBras();

/**
 * @brief Convertit un angle de pose (celui écrit dans les chorégraphies) en
 *        angle réellement envoyé au servo : plage du coude droit, correction
 *        du servo, effet miroir à droite et limites.
 * @param servo     Servo visé.
 * @param anglePose Angle de pose (épaules 0 à 180, coudes 75 à 105).
 * @return Angle brut à donner à BougerServo().
 */
uint8_t AngleServo(ServoBras servo, uint8_t anglePose);

/**
 * @brief Envoie un servo à un angle (angle brut : pas d'effet miroir).
 *        Les coudes sont limités à leur plage (coude droit : 30..60 logique).
 * @param servo Servo à bouger.
 * @param angle Angle en degrés (0 à 180).
 */
void BougerServo(ServoBras servo, uint8_t angle);

/**
 * @brief Amène un servo à un angle doucement (bloquante, angle brut).
 * @param servo Servo à bouger.
 * @param angle Angle final en degrés (0 à 180).
 */
void BougerServoDoucement(ServoBras servo, uint8_t angle);

/**
 * @brief Replace les bras au repos (épaules ANGLE_REPOS_EPAULE, coudes
 *        ANGLE_REPOS_COUDE : 90 à gauche, 45 à droite après conversion).
 * @param facteurVitesse 1.0 = normal, 2.0 = 2x plus vite, 0.5 = 2x plus lent.
 */
void BrasAuRepos(float facteurVitesse = VITESSE_NORMALE);

/**
 * @brief Amène les 4 servos à une position en même temps, doucement (bloquante).
 *        Les angles du côté droit sont donnés comme pour le côté gauche :
 *        l'effet miroir (COTE_DROIT_INVERSE) est appliqué automatiquement.
 * @param epauleGauche   Angle de l'épaule gauche (0 à 180).
 * @param coudeGauche    Angle du coude gauche (75 à 105).
 * @param epauleDroite   Angle de l'épaule droite (0 à 180).
 * @param coudeDroit     Angle du coude droit (75 à 105, converti en 30 à 60).
 * @param facteurVitesse 1.0 = normal, 2.0 = 2x plus vite, 0.5 = 2x plus lent.
 */
void PositionBras(uint8_t epauleGauche, uint8_t coudeGauche,
                  uint8_t epauleDroite, uint8_t coudeDroit,
                  float facteurVitesse = VITESSE_NORMALE);

/**
 * @brief Démarre une danse de bras et revient TOUT DE SUITE (ne bloque pas).
 *        Les servos bougent ensuite à chaque appel d'ActualiserBras().
 *        Remplace la danse en cours s'il y en a une.
 * @param numero Numéro de la danse (1 à NB_MOUVEMENTS_BRAS).
 */
void DemarrerDanseBras(uint8_t numero);

/**
 * @brief Démarre une danse au hasard, en mode « shuffle » (ne bloque pas) :
 *        chaque danse passe une fois avant qu'un nouveau tour (remélangé)
 *        commence, et jamais deux fois la même de suite.
 * @return Numéro de la danse démarrée (1 à NB_MOUVEMENTS_BRAS).
 */
uint8_t DemarrerDanseBrasAuHasard();

/**
 * @brief Fait avancer la danse en cours. À appeler très souvent (loop(),
 *        boucles d'attente des chorégraphies...). Ne bloque pas.
 * @param facteurVitesse 1.0 = normal, 2.0 = 2x plus vite, 0.5 = 2x plus lent.
 *                       Peut changer d'un appel à l'autre (ex. vitesseBras).
 * @return true tant qu'une danse est en cours.
 */
bool ActualiserBras(float facteurVitesse = VITESSE_NORMALE);

/** @brief Indique si une danse de bras est en cours. */
bool BrasEnDanse();

/** @brief Coupe la danse en cours (les servos restent où ils sont). */
void ArreterDanseBras();

/**
 * @brief Fait une danse en entier (BLOQUANTE : attend la fin).
 * @param numero         Numéro de la danse (1 à NB_MOUVEMENTS_BRAS).
 * @param facteurVitesse 1.0 = normal, 2.0 = 2x plus vite, 0.5 = 2x plus lent.
 */
void LancerMouvementBras(uint8_t numero, float facteurVitesse = VITESSE_NORMALE);

/** @brief Mouvement de bras 1 (A4) : bras levés, coudes qui battent (bloquant). */
void MouvementBras1(float facteurVitesse = VITESSE_NORMALE);

/** @brief Mouvement de bras 2 (A5) : vague (bloquant). */
void MouvementBras2(float facteurVitesse = VITESSE_NORMALE);

/** @brief Mouvement de bras 3 (A6) : DJ, bras droit qui scratche (bloquant). */
void MouvementBras3(float facteurVitesse = VITESSE_NORMALE);

/**
 * @brief Une moitié du geste 6-7 : épaules en bas, un avant-bras en haut,
 *        l'autre en bas. Bouge les coudes d'un coup (ne bloque pas) :
 *        attendre DELAI_67_MS avant la pose suivante.
 * @param gaucheEnHaut true : avant-bras gauche en haut, false : droit en haut.
 */
void Pose67(bool gaucheEnHaut);   // coupe aussi la danse de bras en cours

/**
 * @brief Fait le plus de 6-7 possible pendant une durée (bloquante).
 * @param dureeMs        Durée en millisecondes (ex. DUREE_SPAM_67_MS).
 * @param facteurVitesse 1.0 = normal, 2.0 = 2x plus vite, 0.5 = 2x plus lent.
 * @return Nombre de 6-7 faits.
 */
uint16_t Spam67(unsigned long dureeMs, float facteurVitesse = VITESSE_NORMALE);

#endif
