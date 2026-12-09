#include <Arduino.h>
#include <LibRobus.h>
#include <protocole/protocole.h>
#include <bras-robotique/bras-robotique.h>
#include <microphone/microphone.h>
#include <mouvement/mouvement.h>
#include <protocole/decoder.h>

// ============================================================================
//  TEST : 6-7 lent, épaules au plus bas.
//  Canaux : voir CANAL_SERVO (épaule gauche 1, épaule droite 2).
//  1. Épaules : de l'horizontale (90°) jusqu'au plus bas, coudes pas touchés
//  2. Coudes au repos (gauche 90°, droit 45°)
//  3. En boucle : 6-7 lent avec les coudes (80 <-> 100, droit 35 <-> 55)
// ============================================================================

const unsigned long DELAI_TEST_MS = 50;   // 50 ms par degré pour la descente
const float VITESSE_67_TEST = 0.1f;       // 10x plus lent : 50 ms par degré

// Amène les deux épaules ensemble, degré par degré, sans toucher aux coudes
void EpaulesVers(uint8_t angle)
{
    // AngleServo applique la correction, le plancher et le miroir à droite
    uint8_t cibleGauche = AngleServo(EPAULE_GAUCHE, angle);
    uint8_t cibleDroite = AngleServo(EPAULE_DROITE, angle);
    while (anglesActuels[EPAULE_GAUCHE] != cibleGauche ||
           anglesActuels[EPAULE_DROITE] != cibleDroite)
    {
        uint8_t g = anglesActuels[EPAULE_GAUCHE];
        uint8_t d = anglesActuels[EPAULE_DROITE];
        if (g != cibleGauche) BougerServo(EPAULE_GAUCHE, g < cibleGauche ? g + 1 : g - 1);
        if (d != cibleDroite) BougerServo(EPAULE_DROITE, d < cibleDroite ? d + 1 : d - 1);
        delay(DELAI_TEST_MS);
    }
}

void setup()
{
    BoardInit();                             // démarre aussi le moniteur série à 9600
    pca9685.begin();                         // carte des servos seulement
    pca9685.setPWMFreq(FREQUENCE_SERVO_HZ);
    delay(10);
    Serial.println("=== TEST : 6-7 lent, epaules au plus bas ===");

    // 1. Épaules : horizontale, puis descente au plus bas
    Serial.println("1. Epaules au plus bas...");
    BougerServo(EPAULE_GAUCHE, AngleServo(EPAULE_GAUCHE, 90));
    BougerServo(EPAULE_DROITE, AngleServo(EPAULE_DROITE, 90));
    delay(1000);
    EpaulesVers(ANGLE_REPOS_EPAULE);

    // 2. Coudes au repos, directement (premier signal qu'ils reçoivent)
    Serial.println("2. Coudes au repos...");
    BougerServo(COUDE_GAUCHE, AngleServo(COUDE_GAUCHE, ANGLE_REPOS_COUDE));
    BougerServo(COUDE_DROIT,  AngleServo(COUDE_DROIT,  ANGLE_REPOS_COUDE));
    delay(1000);

    AfficherAnglesBras();
    Serial.println("3. 6-7 en boucle...");
}

void loop()
{
    // Ordre : épaule G, coude G, épaule D, coude D, vitesse.
    // Épaules à 0 : elles restent au plancher. Coude droit converti en 30..60.
    Serial.println("6 : avant-bras gauche en haut");
    PositionBras(ANGLE_67_EPAULE, ANGLE_67_COUDE_HAUT,
                 ANGLE_67_EPAULE, ANGLE_67_COUDE_BAS_DROIT, VITESSE_67_TEST);

    Serial.println("7 : avant-bras droit en haut");
    PositionBras(ANGLE_67_EPAULE, ANGLE_67_COUDE_BAS,
                 ANGLE_67_EPAULE, ANGLE_67_COUDE_HAUT, VITESSE_67_TEST);
}

// ============================================================================
//  MAIN NORMAL (en commentaire). Pour le remettre : effacer le main de test
//  ci-dessus et enlever les lignes « #if 0 » et « #endif » ci-dessous.
// ============================================================================
#if 0
void setup()
{
    BoardInit();
    MotorsInit();
    initialisationcapteur();
    MusiqueInit();
    BrasInit();
    DecoderInit();
    MicroInit();
    randomSeed(analogRead(A15)); //pour utiliser random
}

void loop()
{
    ActualiserDecoder(); // FONCTION POUR TRAITER LES MESSAGES
    EnvoyerEtatMusique();

    if (arretUrgence)
    {
        stopMotors();
        ArreterDanseBras();
        return;
    }

    ActualiserBras(vitesseBras); // les bras avancent à chaque tour de loop()

    // Bumper arrière : spam de 6-7 pendant 1 minute (non interruptible)
    static bool bumperArriereAvant = false;
    bool bumperArriere = ROBUS_IsBumper(REAR);
    if (bumperArriere && !bumperArriereAvant)   // seulement au moment de l'appui
    {
        stopMotors();
        Spam67(DUREE_SPAM_67_MS);
    }
    bumperArriereAvant = bumperArriere;

    // Mode automatique : une danse, puis loop() recommence -> la suivante
    if (modeRobot == MODE_AUTOMATIQUE && MusiqueJoue())
    {
        // Les bras démarrent (sans bloquer), puis les roues dansent :
        // les bras bougent pendant la chorégraphie. Une danse de bras pas
        // finie continue au lieu d'être coupée.
        if (!BrasEnDanse())
        {
            DemarrerDanseBrasAuHasard();
        }
        Choregraphie_hasard();
    }

    if(ClapDetecte() && !MusiqueJoue()){
        JouerMusiqueAuHasard();
        DemarrerDanseBrasAuHasard(); // les bras dansent pendant que loop() tourne
    }


}
#endif
