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

const uint8_t NB_CHOREGRAPHIES = 14;
// Broches des capteurs de ligne (Zone de danse - C5)
constexpr uint8_t PIN_CAPTEUR_CENTRE = A12; // U2
constexpr uint8_t PIN_CAPTEUR_GAUCHE = A11; // U3
constexpr uint8_t PIN_CAPTEUR_DROITE = A13; // U1

// Écart minimal par rapport au sol calibré pour détecter la bordure
constexpr int MARGE_DETECTION = 110;

void mouvement_manuellement(int direction);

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
void Choregraphie14();//67

/**
 * @brief selon direction 0 a 5 fait le mouvement
 */

void mouvement_manuellement(int direction);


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
