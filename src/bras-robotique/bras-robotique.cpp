/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    bras-robotique.cpp
 *  @brief   Commande des bras du robot (servomoteurs sur carte PCA9685).
 *
 *  @details Code des fonctions déclarées dans bras-robotique.h.
 *           Chaque fonction du .h doit être écrite ici, avec exactement la même
 *           signature. Les explications (paramètres, retour) sont dans le .h.
 *
 *  @author  Samit Adelyar
 *  @date    2026-11-13
 * ============================================================================
 */

#include <bras-robotique/bras-robotique.h>

// --- Variables globales (déclarées « extern » dans le .h) ---
Adafruit_PWMServoDriver pca9685 = Adafruit_PWMServoDriver(ADRESSE_PCA9685);
uint8_t anglesActuels[NB_SERVOS_BRAS] = {ANGLE_REPOS, ANGLE_REPOS, ANGLE_REPOS, ANGLE_REPOS};

void BrasInit(){
    pca9685.begin();                          // démarre l'I2C (pins 20/21)
    pca9685.setPWMFreq(FREQUENCE_SERVO_HZ);   // 50 Hz pour des servos
    delay(10);                                // laisse la carte démarrer
    BrasAuRepos();
}

void BougerServo(ServoBras servo, uint8_t angle){
    angle = constrain(angle, ANGLE_MIN, ANGLE_MAX);
    uint16_t impulsion = map(angle, ANGLE_MIN, ANGLE_MAX, IMPULSION_MIN, IMPULSION_MAX);
    pca9685.setPWM(servo, 0, impulsion);
    anglesActuels[servo] = angle;
}

void BougerServoDoucement(ServoBras servo, uint8_t angle){
    angle = constrain(angle, ANGLE_MIN, ANGLE_MAX);
    while(anglesActuels[servo] != angle){
        if(anglesActuels[servo] < angle)
            BougerServo(servo, anglesActuels[servo] + 1);
        else
            BougerServo(servo, anglesActuels[servo] - 1);
        delay(DELAI_PAR_DEGRE_MS);
    }
}

void BrasAuRepos(){
     for (uint8_t i = 0; i < NB_SERVOS_BRAS; i++)
    {
        BougerServo((ServoBras)i, ANGLE_REPOS);
    }
}

void PositionBras(uint8_t epauleGauche, uint8_t coudeGauche,
                  uint8_t epauleDroite, uint8_t coudeDroit){
    // Côté droit monté en miroir : même geste = angle inversé
    if (COTE_DROIT_INVERSE) {
        epauleDroite = ANGLE_MAX - constrain(epauleDroite, ANGLE_MIN, ANGLE_MAX);
        coudeDroit   = ANGLE_MAX - constrain(coudeDroit,   ANGLE_MIN, ANGLE_MAX);
    }

    // Cible de chaque servo, dans l'ordre de l'enum ServoBras
    uint8_t cibles[NB_SERVOS_BRAS] = {epauleGauche, coudeGauche, epauleDroite, coudeDroit};
    for (uint8_t i = 0; i < NB_SERVOS_BRAS; i++) {
        cibles[i] = constrain(cibles[i], ANGLE_MIN, ANGLE_MAX);
    }

    // Chaque tour : tous les servos qui ne sont pas arrivés avancent d'un degré.
    // Ils bougent donc ensemble, au lieu d'un après l'autre.
    bool enMouvement = true;
    while (enMouvement) {
        enMouvement = false;
        for (uint8_t i = 0; i < NB_SERVOS_BRAS; i++) {
            if (anglesActuels[i] < cibles[i]) {
                BougerServo((ServoBras)i, anglesActuels[i] + 1);
                enMouvement = true;
            } else if (anglesActuels[i] > cibles[i]) {
                BougerServo((ServoBras)i, anglesActuels[i] - 1);
                enMouvement = true;
            }
        }
        if (enMouvement) delay(DELAI_PAR_DEGRE_MS);
    }
}

// ----------------------------------------------------------------------------
// Mouvements de danse. Les angles sont des valeurs de départ : à ajuster une
// fois les bras montés (ANGLE_REPOS = 90 = bras le long du corps, à vérifier).
// Ordre des paramètres : épaule G, coude G, épaule D, coude D.
// ----------------------------------------------------------------------------

/** A4 — Les deux bras en l'air, les coudes battent la mesure. */
void MouvementBras1(){
    PositionBras(170, 90, 170, 90);         // bras levés
    for (uint8_t i = 0; i < 4; i++) {
        PositionBras(170, 50, 170, 50);     // coudes pliés
        PositionBras(170, 130, 170, 130);   // coudes tendus
    }
    BrasAuRepos();
}

/** A5 — Vague : un bras monte pendant que l'autre descend. */
void MouvementBras2(){
    for (uint8_t i = 0; i < 3; i++) {
        PositionBras(160, 90, 20, 90);      // gauche en haut, droite en bas
        PositionBras(20, 90, 160, 90);      // droite en haut, gauche en bas
    }
    BrasAuRepos();
}

/** A6 — DJ : bras gauche levé, bras droit « scratche » devant lui. */
void MouvementBras3(){
    PositionBras(160, 90, 90, 60);          // gauche levé, droite devant
    for (uint8_t i = 0; i < 6; i++) {
        PositionBras(160, 90, 90, 40);      // scratch vers l'intérieur
        PositionBras(160, 90, 90, 80);      // scratch vers l'extérieur
    }
    BrasAuRepos();
}

void LancerMouvementBras(uint8_t numero){
    switch (numero) {
    case 1: MouvementBras1(); break;
    case 2: MouvementBras2(); break;
    case 3: MouvementBras3(); break;
    default: break;   // numéro invalide (ex. message corrompu) : on ne bouge pas
    }
}

void TenirTelecommande(){
    // Épaules au repos, coudes pliés vers l'avant pour former un support
    PositionBras(ANGLE_REPOS, ANGLE_TENIR_TELECOMMANDE,
                 ANGLE_REPOS, ANGLE_TENIR_TELECOMMANDE);
}

void LacherTelecommande(){
    PositionBras(ANGLE_REPOS, ANGLE_REPOS, ANGLE_REPOS, ANGLE_REPOS);
}

void Pose67(bool gaucheEnHaut){
    uint8_t epauleGauche = gaucheEnHaut ? ANGLE_67_HAUT : ANGLE_67_BAS;
    uint8_t epauleDroite = gaucheEnHaut ? ANGLE_67_BAS  : ANGLE_67_HAUT;

    // Côté droit monté en miroir (même règle que PositionBras)
    if (COTE_DROIT_INVERSE) {
        epauleDroite = ANGLE_MAX - epauleDroite;
    }

    // BougerServo et non PositionBras : on saute directement à l'angle,
    // c'est beaucoup plus rapide (PositionBras avance de 1° toutes les 5 ms).
    BougerServo(EPAULE_GAUCHE, epauleGauche);
    BougerServo(EPAULE_DROITE, epauleDroite);
}

uint16_t Spam67(unsigned long dureeMs){
    uint16_t compteur = 0;
    unsigned long debut = millis();

    while (millis() - debut < dureeMs) {
        Pose67(true);            // 6
        delay(DELAI_67_MS);
        Pose67(false);           // 7
        delay(DELAI_67_MS);
        compteur++;
    }

    BrasAuRepos();
    Serial.print("6-7 faits : ");
    Serial.println(compteur);
    return compteur;
}
