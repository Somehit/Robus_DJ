/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    mouvement.cpp
 *  @brief   Chorégraphies du robot et sécurité des déplacements.
 *
 *  @details Code des fonctions déclarées dans mouvement.h.
 *           Chaque fonction du .h doit être écrite ici, avec exactement la même
 *           signature. Les explications (paramètres, retour) sont dans le .h.
 *
 *  @author  Charles Croteau
 *  @date    2026-11-13
 * ============================================================================
 */

#include <mouvement/mouvement.h>
#include <securite/securite.h>
#include <protocole/decoder.h>             // ActualiserDecoder, modeRobot, arretUrgence
#include <bras-robotique/bras-robotique.h> // Pose67, BrasAuRepos

int solGauche = 0;
int solCentre = 0;
int solDroite = 0;

// Vitesses du mode manuel (télécommande)
constexpr float VITESSE_MANUEL = 0.40f;
constexpr float VITESSE_MANUEL_ROTATION = 0.25f; // plus lent pour bien viser

// Écart aléatoire des facteurs de vitesse à chaque chorégraphie (±0.2)
constexpr float ECART_VITESSE_HASARD = 0.2f;

/**
 * @brief Fait rouler les deux roues sans bloquer (mode manuel).
 * @param gauche   Sens de la roue gauche (-1, 0 ou 1).
 * @param droite   Sens de la roue droite (-1, 0 ou 1).
 * @param rotation true pour tourner sur place (vitesse réduite).
 */
static void manualMove(int8_t gauche, int8_t droite, bool rotation)
{
    const float vitesse = rotation ? VITESSE_MANUEL_ROTATION : VITESSE_MANUEL;
    // Facteur de base : le mode manuel n'est pas affecté par le hasard
    MOTOR_SetSpeed(LEFT, gauche * vitesse * FACTEUR_VITESSE_ROUES);
    MOTOR_SetSpeed(RIGHT, droite * vitesse * FACTEUR_VITESSE_ROUES);
}

void mouvement_manuellement(int direction)
{
    switch (direction)
    {
    case 1:
        manualMove(1, 1, false); // avance droit
        break;
    case 2:
        manualMove(-1, -1, false); // reculer
        break;
    case 3:
        manualMove(-1, 1, true); // tourner a gauche
        break;
    case 4:
        manualMove(1, -1, true); // tourner a droite
        break;
    case 5:
        manualMove(0.5, 1, false); // avance diagonale a gauche
        break;
    case 6:
        manualMove(1, 0.5, false); // avance diagonale a droite
        break;
    case 7:
        manualMove(-0.5, -1, false); // recule diagonale a gauche
        break;
    case 8:
        manualMove(-1, -0.5, false); // recule diagonale a droite
        break;
    default:
        manualMove(0, 0, false); // 0 : arret
        break;
    }
}

// Vérifie si un capteur voit la ligne
bool ligneDetectee()
{
    int g = analogRead(PIN_CAPTEUR_GAUCHE);
    int c = analogRead(PIN_CAPTEUR_CENTRE);
    int d = analogRead(PIN_CAPTEUR_DROITE);

    return (abs(g - solGauche) > MARGE_DETECTION) ||
           (abs(c - solCentre) > MARGE_DETECTION) ||
           (abs(d - solDroite) > MARGE_DETECTION);
}

// Avance vers l'intérieur du carré tout en surveillant les autres bords
void avancerVersCentre(int dureeMs)
{
    for (int t = 0; t < dureeMs; t += 10)
    {
        ActualiserBras(vitesseBras);
        if (ligneDetectee())
        {
            stopMotors();
            return; // Arrêt immédiat si on approche d'un autre côté du carré
        }
        SetVitesseRoue(LEFT, 0.30f);
        SetVitesseRoue(RIGHT, 0.30f);
        delay(10);
    }
    stopMotors();
}

void initialisationcapteur()
{
    pinMode(PIN_CAPTEUR_GAUCHE, INPUT);
    pinMode(PIN_CAPTEUR_CENTRE, INPUT);
    pinMode(PIN_CAPTEUR_DROITE, INPUT);

    long sommeG = 0;
    long sommeC = 0;
    long sommeD = 0;

    for (int i = 0; i < 20; i++)
    {
        sommeG += analogRead(PIN_CAPTEUR_GAUCHE);
        sommeC += analogRead(PIN_CAPTEUR_CENTRE);
        sommeD += analogRead(PIN_CAPTEUR_DROITE);
        delay(5);
    }

    solGauche = sommeG / 20;
    solCentre = sommeC / 20;
    solDroite = sommeD / 20;
}
// retourne true si voit ligne et contourne, sinon false
bool resterzone()
{
    int g = analogRead(PIN_CAPTEUR_GAUCHE);
    int c = analogRead(PIN_CAPTEUR_CENTRE);
    int d = analogRead(PIN_CAPTEUR_DROITE);

    bool ligneGauche = (abs(g - solGauche) > MARGE_DETECTION);
    bool ligneCentre = (abs(c - solCentre) > MARGE_DETECTION);
    bool ligneDroite = (abs(d - solDroite) > MARGE_DETECTION);

    if (ligneCentre || (ligneGauche && ligneDroite))
    {
        stopMotors();
        moveForward(-0.12f);
        rotateDegrees(random(135, 166));
        avancerVersCentre(1200);
        return true;
    }
    else if (ligneGauche)
    {
        stopMotors();
        moveForward(-0.10f);
        rotateDegrees(120);
        avancerVersCentre(1200);
        return true;
    }
    else if (ligneDroite)
    {
        stopMotors();
        moveForward(-0.10f);
        rotateDegrees(-120);
        avancerVersCentre(1200);
        return true;
    }
    return false;
}
/**
 * @brief Écoute la manette et indique si la chorégraphie doit s'arrêter
 *        (arrêt d'urgence, passage en manuel ou pause reçue).
 *        Arrête les moteurs si c'est le cas.
 */
static bool choregraphieInterrompue()
{
    ActualiserDecoder();
    if (arretUrgence || modeRobot != MODE_AUTOMATIQUE || interrompreChoregraphie)
    {
        stopMotors();
        return true;
    }
    return false;
}

// Condition d'arrêt pour moveForward() pendant une chorégraphie
static bool ligneOuInterruption()
{
    return choregraphieInterrompue() || ligneDetectee();
}

// remplace delay dans les choregraphie en verifiant les ligne en meme temp
bool lignecoregraphie(int dureeMs)
{
    for (int t = 0; t < dureeMs; t += 10)
    {
        // Les bras dansent pendant que les roues dansent
        ActualiserBras(vitesseBras);

        // Écoute la manette pendant la danse
        if (choregraphieInterrompue())
        {
            return false; // la chorégraphie fait "return"
        }

        if (resterzone() == true)
        {
            return false;
        }
        delay(10);
    }
    return true;
}
bool lignecoregraphieAvance(int dureeMs) // si coregraphie recule (11)
{
    for (int t = 0; t < dureeMs; t += 10)
    {
        ActualiserBras(vitesseBras); // les bras dansent aussi pendant le moonwalk
        if (choregraphieInterrompue())
        {
            return false;
        }
        if (ligneDetectee())
        {

            SetVitesseRoue(LEFT, 0.30f);
            SetVitesseRoue(RIGHT, 0.30f);
            delay(3000);
            stopMotors();
            delay(300);
            return false;
        }
        delay(10);
    }
    return true;
}

void Choregraphie1() // Cercle gauche
{
    SetVitesseRoue(LEFT, 0.6f);
    SetVitesseRoue(RIGHT, 0.3f);

    if (lignecoregraphie(3500) == false)
    {
        return;
    }

    stopMotors();
}
void Choregraphie2() // Cercle droite
{
    SetVitesseRoue(LEFT, 0.3f);
    SetVitesseRoue(RIGHT, 0.6f);

    if (lignecoregraphie(3500) == false)
    {
        return;
    }

    stopMotors();
}

void Choregraphie3() // 360 /reverse 360
{
    rotateDegrees(360);
    if (lignecoregraphie(300) == false)
    {
        return;
    }
    stopMotors();
    rotateDegrees(-360);
    if (lignecoregraphie(300) == false)
    {
        return;
    }
    stopMotors();
}
void Choregraphie4() // spirale
{
    for (float d = -0.35f; d < 0.35f; d += 0.01f)
    {
        SetVitesseRoue(LEFT, 0.65);
        SetVitesseRoue(RIGHT, d);
        if (lignecoregraphie(100) == false)
        {
            return;
        }
    }
    for (float d = 0.35f; d > -0.35f; d -= 0.01f)
    {
        SetVitesseRoue(LEFT, 0.65);
        SetVitesseRoue(RIGHT, d);
        if (lignecoregraphie(100) == false)
        {
            return;
        }
    }
    stopMotors();
}

void Choregraphie5() // dvd
{
    unsigned long debut = millis();

    while (millis() - debut < 20000)
    {
        moveForward(3.0f, ligneOuInterruption, 0.3f * facteurVitesseRoues);
        if (choregraphieInterrompue())
        {
            return;
        }
        int g = analogRead(PIN_CAPTEUR_GAUCHE);
        int c = analogRead(PIN_CAPTEUR_CENTRE);
        int d = analogRead(PIN_CAPTEUR_DROITE);

        bool ligneGauche = (abs(g - solGauche) > MARGE_DETECTION);
        bool ligneCentre = (abs(c - solCentre) > MARGE_DETECTION);
        bool ligneDroite = (abs(d - solDroite) > MARGE_DETECTION);

        if (ligneCentre || (ligneGauche && ligneDroite))
        {
            stopMotors();
            rotateDegrees(random(135, 166));
        }
        else if (ligneGauche)
        {
            stopMotors();
            rotateDegrees(120);
        }
        else if (ligneDroite)
        {
            stopMotors();
            rotateDegrees(-120);
        }

        SetVitesseRoue(LEFT, 0.4f);
        SetVitesseRoue(RIGHT, 0.4f);
        ActualiserBras(vitesseBras);
        delay(10);
    }
    stopMotors();
}
void Choregraphie6() // demi cercle
{
    for (int i = 0; i < 2; i++)
    {
        SetVitesseRoue(LEFT, 0.45);
        SetVitesseRoue(RIGHT, 0.20);
        if (lignecoregraphie(1000) == false)
        {
            return;
        }
        SetVitesseRoue(LEFT, 0.20);
        SetVitesseRoue(RIGHT, 0.45);
        if (lignecoregraphie(1000) == false)
        {
            return;
        }
    }
    stopMotors();
}

void Choregraphie7() // triangle
{
    moveForward(0.3, ligneOuInterruption);
    if (choregraphieInterrompue())
        return;
    if (resterzone() == true)
        return;
    rotateDegrees(120);
    if (lignecoregraphie(200) == false)
    {
        return;
    }
    moveForward(0.3, ligneOuInterruption);
    if (choregraphieInterrompue())
        return;
    if (resterzone() == true)
        return;
    rotateDegrees(120);
    if (lignecoregraphie(200) == false)
    {
        return;
    }
    moveForward(0.3, ligneOuInterruption);
    if (choregraphieInterrompue())
        return;
    if (resterzone() == true)
        return;
    rotateDegrees(120);
    if (lignecoregraphie(200) == false)
    {
        return;
    }
    stopMotors();
}

void Choregraphie8() // poisson
{
    for (int i = 0; i < 15; i++)
    {
        SetVitesseRoue(LEFT, 0.1);
        SetVitesseRoue(RIGHT, 0.45);
        if (lignecoregraphie(150) == false)
        {
            return;
        }
        SetVitesseRoue(LEFT, 0.45);
        SetVitesseRoue(RIGHT, 0.1);
        if (lignecoregraphie(150) == false)
        {
            return;
        }
    }
    stopMotors();
}
void Choregraphie9() // sprint
{
    SetVitesseRoue(LEFT, 0.99);
    SetVitesseRoue(RIGHT, 0.99);
    if (lignecoregraphie(9000) == false)
    {
        return;
    }
    stopMotors();
}
void Choregraphie10() // echaufement, sprint
{
    for (int i = 0; i < 2; i++)
    {
        SetVitesseRoue(LEFT, 0.0f);
        SetVitesseRoue(RIGHT, 0.45);
        if (lignecoregraphie(150) == false)
        {
            return;
        }
        SetVitesseRoue(LEFT, 0.0f);
        SetVitesseRoue(RIGHT, -0.45);
        if (lignecoregraphie(300) == false)
        {
            return;
        }
        SetVitesseRoue(LEFT, 0.45);
        SetVitesseRoue(RIGHT, 0.0);
        if (lignecoregraphie(300) == false)
        {
            return;
        }
        SetVitesseRoue(LEFT, -0.45);
        SetVitesseRoue(RIGHT, 0.0);
        if (lignecoregraphie(300) == false)
        {
            return;
        }
    }
    SetVitesseRoue(LEFT, 0.85);
    SetVitesseRoue(RIGHT, 0.85);
    if (lignecoregraphie(9000) == false)
    {
        return;
    }
    stopMotors();
}
void Choregraphie11() // echaufement, pas de sprint
{
    for (int i = 0; i < 2; i++)
    {
        SetVitesseRoue(LEFT, 0.0f);
        SetVitesseRoue(RIGHT, 0.45);
        if (lignecoregraphie(150) == false)
        {
            return;
        }
        SetVitesseRoue(LEFT, 0.0f);
        SetVitesseRoue(RIGHT, -0.45);
        if (lignecoregraphie(300) == false)
        {
            return;
        }
        SetVitesseRoue(LEFT, 0.45);
        SetVitesseRoue(RIGHT, 0.0);
        if (lignecoregraphie(300) == false)
        {
            return;
        }
        SetVitesseRoue(LEFT, -0.45);
        SetVitesseRoue(RIGHT, 0.0);
        if (lignecoregraphie(300) == false)
        {
            return;
        }
    }
    stopMotors();
}
void Choregraphie12() // moon walk
{
    for (int i = 0; i < 10; i++)
    {

        SetVitesseRoue(LEFT, -0.35f);
        SetVitesseRoue(RIGHT, -0.20f);
        if (lignecoregraphieAvance(500) == false)
        {
            return;
        }
        SetVitesseRoue(LEFT, -0.20f);
        SetVitesseRoue(RIGHT, -0.35f);
        if (lignecoregraphieAvance(500) == false)
        {
            return;
        }
        stopMotors();

        if (ligneDetectee())
        {
            avancerVersCentre(1200);
            return;
        }
    }
    stopMotors();
}
void Choregraphie13() // huit
{
    SetVitesseRoue(LEFT, 0.6);
    SetVitesseRoue(RIGHT, 0.15);
    if (lignecoregraphie(2500) == false)
    {
        return;
    }
    SetVitesseRoue(LEFT, 0.15);
    SetVitesseRoue(RIGHT, 0.6);
    if (lignecoregraphie(2500) == false)
    {
        return;
    }
    stopMotors();
}

void Choregraphie14() // 67 : geste 6-7 avec les bras en se dandinant
{
    for (int i = 0; i < 8; i++)
    {
        Pose67(true);                 // 6 : avant-bras gauche en haut
        SetVitesseRoue(LEFT, -0.25f); // pivote un peu à gauche
        SetVitesseRoue(RIGHT, 0.25f);
        if (lignecoregraphie(250) == false)
        {
            BrasAuRepos();
            return;
        }

        Pose67(false);               // 7 : avant-bras droit en haut
        SetVitesseRoue(LEFT, 0.25f); // pivote un peu à droite
        SetVitesseRoue(RIGHT, -0.25f);
        if (lignecoregraphie(250) == false)
        {
            BrasAuRepos();
            return;
        }
    }
    stopMotors();
    BrasAuRepos();
}

void Choregraphie_hasard()
{
    // Vitesse au hasard pour cette danse : base ± ECART_VITESSE_HASARD
    // (même écart pour les bras et les roues, pour qu'ils restent synchronisés)
    const int ecartMax = (int)(ECART_VITESSE_HASARD * 100.0f + 0.5f);
    float ecart = random(-ecartMax, ecartMax + 1) / 100.0f;
    vitesseBras = VITESSE_NORMALE + ecart;
    facteurVitesseRoues = FACTEUR_VITESSE_ROUES + ecart;

    static int derniere = -1;
    int nombre = 0;
    nombre = random(NB_CHOREGRAPHIES); // donne 0, 1 ou 2
    while (nombre == derniere)
    {
        nombre = random(NB_CHOREGRAPHIES);
    }
    derniere = nombre;

    if (nombre == 0)
    {
        Choregraphie1();
    }
    else if (nombre == 1)
    {
        Choregraphie2();
    }

    else if (nombre == 2)
    {
        Choregraphie3();
    }

    else if (nombre == 3)
    {
        Choregraphie4();
    }

    else if (nombre == 4)
    {
        Choregraphie5();
    }
    else if (nombre == 5)
    {
        Choregraphie6();
    }

    else if (nombre == 6)
    {
        Choregraphie7();
    }

    else if (nombre == 7)
    {
        Choregraphie8();
    }
    else if (nombre == 8)
    {
        Choregraphie9();
    }
    else if (nombre == 9)
    {
        Choregraphie10();
    }
    else if (nombre == 10)
    {
        Choregraphie11();
    }
    else if (nombre == 11)
    {
        Choregraphie12();
    }
    else if (nombre == 12)
    {
        Choregraphie13();
    }
    else if (nombre == 13)
    {
        Choregraphie14();
    }
}
