#include <Arduino.h>
#include <LibRobus.h>
#include <protocole/protocole.h>
#include <bras-robotique/bras-robotique.h>
#include <microphone/microphone.h>
#include <mouvement/mouvement.h>
#include <protocole/decoder.h>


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

    // Hors danse automatique : vitesses de base (le hasard ne sert qu'aux chorégraphies)
    if (modeRobot != MODE_AUTOMATIQUE || !MusiqueJoue())
    {
        vitesseBras = VITESSE_NORMALE;
        facteurVitesseRoues = FACTEUR_VITESSE_ROUES;
    }

    ActualiserBras(vitesseBras); // les bras avancent à chaque tour de loop()

    // Bumper arrière : spam de 6-7 pendant 1 minute (non interruptible)
    static bool bumperArriereAvant = false;
    bool bumperArriere = ROBUS_IsBumper(REAR);
    if (bumperArriere && !bumperArriereAvant)   // seulement au moment de l'appui
    {
        setup();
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
        interrompreChoregraphie = false; // une ancienne pause ne coupe pas la nouvelle danse
        Choregraphie_hasard();

        // Pause reçue de la manette pendant la danse : tout s'arrête
        if (interrompreChoregraphie)
        {
            stopMotors();
            ArreterDanseBras();
        }
    }


    if(ClapDetecte() && !MusiqueJoue()){
        JouerMusiqueAuHasard();
        DemarrerDanseBrasAuHasard(); // les bras dansent pendant que loop() tourne
    }

}

// void loop() {
//     // Test du suiveur de ligne : affiche les 3 capteurs dans le moniteur série
//     int gauche = analogRead(PIN_CAPTEUR_GAUCHE);
//     int centre = analogRead(PIN_CAPTEUR_CENTRE);
//     int droite = analogRead(PIN_CAPTEUR_DROITE);

//     Serial.print("Gauche: ");
//     Serial.print(gauche);
//     Serial.print(" | Centre: ");
//     Serial.print(centre);
//     Serial.print(" | Droite: ");
//     Serial.print(droite);
//     Serial.print(" | Ligne: ");
//     Serial.println(ligneDetectee() ? "OUI" : "non");

//     delay(200); // 5 lectures par seconde, assez lent pour lire
// }
