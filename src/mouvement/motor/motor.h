/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    motor.h
 *  @brief   Déplacements de base du robot : avancer, tourner, arrêter.
 *
 *  Tâches :
 *    C6 S'assurer de la calibration du PID du robot
 *
 *  @author  Équipe Robot DJ — calibration PID : Francois Mathieu
 *  @date    2026-11-13
 * ============================================================================
 */

#ifndef MOTOR_H
#define MOTOR_H

#include <config.h>

struct MotorSettings {
    float pidKp;
    float pidKi;
    float wheelCountRatio;
    float maxPidCorrection;
    float rotationPidKp;
    float rotationPidKi;
    float rotationMaxPidCorrection;
    float distanceCalibrationFactor;
    uint16_t rotationTargetCounts;
};

enum RotationDirection : uint8_t {
    ROTATE_LEFT,
    ROTATE_RIGHT
};

constexpr uint8_t ID_PIN = 28;

constexpr unsigned long ACCELERATION_DURATION_MS = 1000;
constexpr float DECELERATION_START_RATIO = 0.50f;
// Facteur global appliqué à toutes les vitesses des roues
// (0.5 = 2x plus lent, 1.0 = vitesses d'origine)
constexpr float FACTEUR_VITESSE_ROUES = 0.5f;

// Facteur réellement appliqué par SetVitesseRoue() (base ± hasard en mode auto)
extern float facteurVitesseRoues;

constexpr float TARGET_SPEED = 0.60f * FACTEUR_VITESSE_ROUES;
constexpr float MIN_SPEED = 0.15f; // plancher anti-calage : pas réduit
constexpr float BACKWARD_SPEED = 0.25f * FACTEUR_VITESSE_ROUES;

constexpr unsigned long PID_INTERVAL_MS = 5;
constexpr uint16_t ENCODER_COUNTS_PER_REVOLUTION = 3200;
constexpr float WHEEL_CIRCUMFERENCE_CM = 23.876104f;

constexpr unsigned long ROTATION_ACCELERATION_DURATION_MS = 600;
constexpr float ROTATION_DECELERATION_START_RATIO = 0.50f;
constexpr float ROTATION_SPEED = 0.60f * FACTEUR_VITESSE_ROUES;

// Fin de rotation: chaque roue est ramenee vers sa propre cible
constexpr unsigned long ROTATION_SETTLE_MS = 100;
constexpr unsigned long ROTATION_CORRECTION_TIMEOUT_MS = 1000;
constexpr uint16_t ROTATION_TOLERANCE_COUNTS = 25;

constexpr MotorSettings MOTOR_SETTINGS_A = {
    .pidKp = 0.0035f,
    .pidKi = 0.0005f,
    .wheelCountRatio = 1.0f,
    .maxPidCorrection = 0.10f,
    .rotationPidKp = 0.0035f,
    .rotationPidKi = 0.0015f,
    .rotationMaxPidCorrection = 0.15f,
    .distanceCalibrationFactor = 1.0f,
    .rotationTargetCounts = 2061,
};

constexpr MotorSettings MOTOR_SETTINGS_B = {
    .pidKp = 0.0035f,
    .pidKi = 0.0005f,
    .wheelCountRatio = 1.0f,
    .maxPidCorrection = 0.10f,
    .rotationPidKp = 0.0035f,
    .rotationPidKi = 0.0015f,
    .rotationMaxPidCorrection = 0.15f,
    .distanceCalibrationFactor = 1.0f,
    .rotationTargetCounts = 2008,
};

// Reglages du robot actuel (A ou B), choisis dans MotorsInit()
extern MotorSettings currentMotorSettings;

/**
 * Remet les encodeurs a zero, arrete les moteurs et choisit les
 * reglages (A ou B) selon la broche d'identification du robot.
 */
void MotorsInit();

/**
 * Comme MOTOR_SetSpeed, mais applique facteurVitesseRoues.
 * À utiliser pour les vitesses "en dur" des chorégraphies.
 */
inline void SetVitesseRoue(uint8_t roue, float vitesse)
{
    MOTOR_SetSpeed(roue, vitesse * facteurVitesseRoues);
}

/**
 * Avance en ligne droite avec acceleration, correction PID et deceleration.
 * Bloque jusqu'a ce que la distance soit parcourue ou qu'un obstacle soit detecte.
 *
 * @param distanceMeters Distance a parcourir en metres (negative = reculer)
 * @param conditionArret Fonction appelee en boucle : si elle retourne true,
 *                       le robot s'arrete avant la fin (ex. ligneDetectee).
 *                       nullptr = aucune condition.
 * @param vitesseMax     Vitesse de croisiere (0 a 1), TARGET_SPEED par defaut.
 * @return true si la distance a ete parcourue, false si conditionArret a coupe.
 */
bool moveForward(float distanceMeters, bool (*conditionArret)() = nullptr,
                 float vitesseMax = TARGET_SPEED);

/**
 * Convertit une distance en metres vers des impulsions d'encodeur.
 */
float metersToCounts(float distanceMeters);

/**
 * @brief Arrete les 2 moteurs
 */
void stopMotors();


/**
 * Tourne le robot sur place d'un quart de tour.
 * Bloque jusqu'a ce que la rotation soit terminee.
 *
 * @param direction Sens de rotation (ROTATE_LEFT ou ROTATE_RIGHT)
 */
void rotate(RotationDirection direction);

/**
 * Tourne le robot sur place selon un nombre d'impulsions d'encodeur.
 *
 * @param direction Sens de rotation
 * @param targetCounts Nombre d'impulsions par roue
 */
void rotateCounts(RotationDirection direction, int32_t targetCounts);

/**
 * Tourne le robot selon un angle specifique.
 * Positif = droite, negatif = gauche.
 *
 * @param degrees Angle en degres
 */
void rotateDegrees(float degrees);

#endif
