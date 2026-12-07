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
constexpr float TARGET_SPEED = 0.60f;
constexpr float MIN_SPEED = 0.15f;
constexpr float BACKWARD_SPEED = 0.25f;

constexpr unsigned long PID_INTERVAL_MS = 5;
constexpr uint16_t ENCODER_COUNTS_PER_REVOLUTION = 3200;
constexpr float WHEEL_CIRCUMFERENCE_CM = 23.876104f;

constexpr unsigned long ROTATION_ACCELERATION_DURATION_MS = 600;
constexpr float ROTATION_DECELERATION_START_RATIO = 0.50f;
constexpr float ROTATION_SPEED = 0.60f;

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
 * Avance en ligne droite avec acceleration, correction PID et deceleration.
 * Bloque jusqu'a ce que la distance soit parcourue ou qu'un obstacle soit detecte.
 *
 * @param distanceMeters Distance a parcourir en metres (negative = reculer)
 */
void moveForward(float distanceMeters);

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

/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    mouvement.h
 *  @brief   Chorégraphies du robot et sécurité des déplacements.
 *
 *  Tâches :
 *    C1 Chorégraphie 1
 *    C2 Chorégraphie 2
 *    C3 Chorégraphie 3
 *    C4 Détecter la présence de l'audience
 *    C5 Empêcher le robot de sortir de la zone (2 x 2 mètres) //
      C6 Mouvement manuelle
 *    C5 Empêcher le robot de sortir de la zone (2 x 2 mètres) //
      C6 Mouvement manuelle
 *
 *  @author  Charles Croteau
 *  @date    2026-11-13
 * ============================================================================
 */

#ifndef MOUVEMENT_H
#define MOUVEMENT_H

#include <config.h>
#include <mouvement/motor/motor.h>

const uint8_t NB_CHOREGRAPHIES = 13;
// Broches des capteurs de ligne (Zone de danse - C5)
constexpr uint8_t PIN_CAPTEUR_CENTRE = A12; // U2
constexpr uint8_t PIN_CAPTEUR_GAUCHE = A11; // U3
constexpr uint8_t PIN_CAPTEUR_DROITE = A13; // U1

// Écart minimal par rapport au sol calibré pour détecter la bordure
constexpr int MARGE_DETECTION = 110;





void Choregraphie1();//cercle gauche
void Choregraphie2();//cercle droit
void Choregraphie3();//360
void Choregraphie4();//spirale
void Choregraphie5();//dvd
void Choregraphie6();//demi cercle
void Choregraphie7();//triangle
void Choregraphie8();//poisson
void Choregraphie9();//sprint
void Choregraphie10();//echaufement sprint
void Choregraphie11();//echauffement sans sprint
void Choregraphie12();//moon walk
void Choregraphie13();//huit

/**
 * @brief selon direction 0 a 5 fait le mouvement
 */
* void mouvement_manuellement(int direction);
 * @brief selon direction 0 a 5 fait le mouvement
 */

/**
 *
 * @brief fait une coregraphie au hasard sans faire la derniere effectuee
 */
void Choregraphie_hasard();




/**
 * @brief Initialise le capteur, et calcul le seuil selon sol
 */
void initialisationcapteur();





/**
 * @brief Analyse les ligne, retourne quand ligne detecter
 *
 */
bool ligneDetectee();


/**
 * @brief Avance vers l'intérieur du carré tout en surveillant les autres bords
 *
 */
void avancerVersCentre(int dureeMs);


/**
 * @brief retourne true si voit ligne et contourne, sinon false
 *
 *
 */
void avancerVersCentre(int dureeMs);


/**
 * @brief retourne true si voit ligne et contourne, sinon false
 *
 */
bool resterzone();


/**
 * @brief remplace delay dans les choregraphie en verifiant les ligne en meme temp
 *
 * @brief remplace delay dans les choregraphie en verifiant les ligne en meme temp
 *
 */
bool lignecoregraphie(int dureeMs);


/**
 * @brief remplace delay dans les choregraphie en verifiant les ligne en meme temp si coregraphie recule
 *
 *
 */
bool lignecoregraphieAvance(int dureeMs);

/**
 * @brief verifie bouton manette effectue manuelle ou automatique(choregraphie)
 *
 *
 */
void executer_mode(int bouton);

/*#
define PIN_CAPTEUR_GAUCHE A11
#define PIN_CAPTEUR_CENTRE A12
#define PIN_CAPTEUR_DROITE A13
#endif


void setup()
{
  BoardInit();
  MotorsInit();
  randomSeed(analogRead(A15));
  delay(1000);



  initialisationcapteur();
  tone(36, 1000, 200);
}

void loop()
{
Choregraphie12();
//Choregraphie_hasard();
delay(200);
}
*/

#endif
