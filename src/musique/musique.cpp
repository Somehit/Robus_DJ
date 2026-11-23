/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    musique.cpp
 *  @brief   Lecture de la musique (lecteur MP3 + enceinte).
 *
 *  @details Code des fonctions déclarées dans musique.h.
 *           Chaque fonction du .h doit être écrite ici, avec exactement la même
 *           signature. Les explications (paramètres, retour) sont dans le .h.
 *
 *  @author  Jérémy Drouin (B3, B4, B5, B7), Yassine Ennaji (B6)
 *  @date    2026-11-13
 * ============================================================================
 */

#include <musique/musique.h>
#include <DFRobotDFPlayerMini.h>

DFRobotDFPlayerMini mp3;


// --- Variables globales (déclarées « extern » dans le .h) ---

// Titres dans le même ordre que les fichiers sur la carte SD (tâche B6).
// Il doit y avoir exactement NB_MUSIQUES titres, de 20 caractères maximum.
const char *const TITRES_MUSIQUES[NB_MUSIQUES] = 
{
    "Ca m'enerve",
    "The Bad Touch",
    "Lush Life",
    "Turn Down For What",
    "I Was Made For Lovin",
    "Melanine",
    "Womanizer",
    "Get Lucky",
    "California Gurls",
    "Light Years",
    "Into The Groove",
    "Easy Lover",
    "Mentir",
    "Under The Bridge",
    "Shut Up And Drive",
    "Whenever Wherever",
    "I Gotta Feeling",
    "No Batidao",
    "One More Time",
    "Passo Bem Solto",
    "Free Bird",
    "I Will Survive",
    "Immortals",
    "Wonderful Time",
    "Lets Do It Again",
    "Alors On Danse",
    "Crazy In Love",
    "Watermelon Sugar",
    "Deux Freres",
    "Zipette",
    "Champs Elysees",
    "Cette Annee La"
};


// -----------------------------------------------------------------------------
// Variables globales
// -----------------------------------------------------------------------------
uint8_t musiqueActuelle = AUCUNE_MUSIQUE;
uint8_t volumeActuel = VOLUME_DEFAUT;
bool musiqueEnCours = false;



// TODO : écrire ici les fonctions déclarées dans musique.h

/* Branchement :

Plain Text
Mega 2560 YX5300
 
TX1 (18) -----> RX
RX1 (19) <----- TX
 
5V -----------> VCC
GND ----------> GND
*/



// -----------------------------------------------------------------------------
// Initialisation du lecteur MP3
// -----------------------------------------------------------------------------

void MusiqueInit()
{
    Serial1.begin(9600);  // MP3 YX5300 communique à 9600 bauds

    Serial2.begin(115200); // ESP32 communique à 115200 bauds

    if (!mp3.begin(Serial1))
    {
    Serial.println("Erreur DFPlayer/YX5300");
    return;
    }

    ModifierVolume(volumeActuel);
}


enum ModeRobot
{
    MODE_AUTOMATIQUE,
    MODE_MANUEL,
    MODE_TEST
};

ModeRobot modeActuel = MODE_AUTOMATIQUE;

// -----------------------------------------------------------------------------
// Communication UART avec l'ESP32.
//
// L'ESP32 reçoit les commandes Bluetooth provenant de la manette
// et transmet un code numérique au Mega.
//
// 1000 = Play / Pause
// 2000 = Musique suivante
// 3000 = Musique précédente
// 4000 = Mode manuel
// 5000 = Mode automatique
// 6000 = Volume +
// 7000 = Volume -
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Fonctionnalité des commandes envoyées par l'ESP32 de la manette 
// --------------------------------------------------------------------

void LireCommandeESP32()
{
    if(Serial2.available())
    {
        int commande = Serial2.parseInt();

        switch(commande)
        {
            case 1000:

                if(musiqueEnCours)
                {
                    PauseMusique();
                }
                else
                {
                    ReprendreMusique();
                }

                break;

            case 2000:

                MusiqueSuivante();

                break;

            case 3000:

                MusiquePrecedente();

                break;

            case 4000:

                modeActuel = MODE_MANUEL;

                break;

            case 5000:

                modeActuel = MODE_AUTOMATIQUE;

                break;

            case 6000:

                ModifierVolume(volumeActuel + 1);

                break;

            case 7000:

                ModifierVolume(volumeActuel - 1);

                break;
        }
    }
}

// -----------------------------------------------------------------------------
// Fonctionnalité des boutons
// --------------------------------------------------------------------

void ActualiserMusique()
{
    // Bouton suivant
    if(digitalRead(PIN_BOUTON_SUIVANT) == LOW)
    {
        MusiqueSuivante();

        delay(250); // anti-rebond
    }

    // Bouton précédent
    if(digitalRead(PIN_BOUTON_PRECEDENT) == LOW)
    {
        MusiquePrecedente();

        delay(250);
    }

    // Bouton lecture / pause
    if(digitalRead(PIN_BOUTON_PLAY_PAUSE) == LOW)
    {
        if(musiqueEnCours)
        {
            PauseMusique();
        }
        else
        {
            JouerMusique();
        }

        delay(250);
    }

    // Volume +
    if(digitalRead(PIN_BOUTON_VOLUME_PLUS) == LOW)
    {
        ModifierVolume(volumeActuel + 1);

        delay(150);
    }

    // Volume -
    if(digitalRead(PIN_BOUTON_VOLUME_MOINS) == LOW)
    {
        ModifierVolume(volumeActuel - 1);

        delay(150);
    }
}

// -----------------------------------------------------------------------------
// Fonction : Lecture d'une chanson sélectionnée
// -----------------------------------------------------------------------------

void JouerMusique()
{
    if(musiqueActuelle == AUCUNE_MUSIQUE)
    {
        return;
    }

    mp3.play(musiqueActuelle + 1);

    musiqueEnCours = true;
}
// -----------------------------------------------------------------------------
// Fonction : Arrêt de la musique
// -----------------------------------------------------------------------------

void ArreterMusique()
{
    mp3.stop();

    musiqueEnCours = false;
}

// -----------------------------------------------------------------------------
// Fonction : Pause
// -----------------------------------------------------------------------------

void PauseMusique()
{
    mp3.pause();

    musiqueEnCours = false;
}

// -----------------------------------------------------------------------------
// Fonction : Reprise
// -----------------------------------------------------------------------------

void ReprendreMusique()
{
    mp3.start();

    musiqueEnCours = true;
}

// -----------------------------------------------------------------------------
// Fonction : Chanson suivante
// -----------------------------------------------------------------------------

void MusiqueSuivante()
{
    musiqueActuelle++;

    if(musiqueActuelle >= NB_MUSIQUES)
    {
        musiqueActuelle = 0;
    }
}

// -----------------------------------------------------------------------------
// Fonction : Chanson précédente
// -----------------------------------------------------------------------------

void MusiquePrecedente()
{
    if(musiqueActuelle == 0)
    {
        musiqueActuelle = NB_MUSIQUES - 1;
    }
    else
    {
        musiqueActuelle--;
    }
}

// -----------------------------------------------------------------------------
// Fonction : Modifier le volume
// -----------------------------------------------------------------------------

void ModifierVolume(uint8_t nouveauVolume)
{
    if(nouveauVolume > VOLUME_MAX)
    {
        nouveauVolume = VOLUME_MAX;
    }

    if(nouveauVolume < VOLUME_MIN)
    {
    nouveauVolume = VOLUME_MIN;
    }

    volumeActuel = nouveauVolume;

    mp3.volume(volumeActuel);
}


// -----------------------------------------------------------------------------
// Fonction : Retourne le titre courant affiché à l'écran LCD
// -----------------------------------------------------------------------------

const char* ObtenirTitreMusique()
{
    if(musiqueActuelle == AUCUNE_MUSIQUE)
    {
        return "Aucune musique";
    }

    return TITRES_MUSIQUES[musiqueActuelle];
}

// -----------------------------------------------------------------------------
// Fonction : Retourne le numéro de la piste MP3 associée
// Exemple :
// musiqueActuelle = 0 -> piste 1
// musiqueActuelle = 1 -> piste 2
// -----------------------------------------------------------------------------

uint8_t ObtenirNumeroPiste()
{
    return musiqueActuelle + 1;
}



