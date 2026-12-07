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
