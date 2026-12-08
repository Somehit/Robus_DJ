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

    if (arretUrgence)
    {
        stopMotors();
        return;
    }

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
        Choregraphie_hasard();
        LancerMouvementBras(random(1, NB_MOUVEMENTS_BRAS + 1));
    }

    if(ClapDetecte() && !MusiqueJoue()){
        JouerMusiqueAuHasard();
        LancerMouvementBras(random(1, NB_MOUVEMENTS_BRAS + 1));
    }


}
