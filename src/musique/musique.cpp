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
struct Piste
{
    const char* titre;
    uint8_t numeroDfPlayer;
};



const Piste PLAYLIST[] =
{
    {"Ca m'enerve", 1},
    {"Turn Down For What", 2},
    {"I Was Made For Lovin", 3},
    {"Melanine", 4},
    {"Get Lucky", 5},
    {"California Gurls", 6},
    {"Light Years", 7},
    {"Into The Groove", 8},
    {"Mentir", 9},
    {"Under The Bridge", 10},
    {"Shut Up And Drive", 11},
    {"Whenever Wherever", 12},
    {"No Batidao", 13},
    {"One More Time", 14},
    {"Passo Bem Solto", 15},
    {"Free Bird", 16},
    {"Immortals", 17},
    {"Wonderful Time", 18},
    {"Lets Do It Again", 19},
    {"Alors On Danse", 20},
    {"Deux Freres", 21},
    {"Zipette", 22},
    {"Champs Elysees", 23},
    {"Cette Annee La", 24},
    {"The Bad Touch", 25},
    {"Lush Life", 26},
    {"Womanizer", 27},
    {"Easy Lover", 28},
    {"I Gotta Feeling", 29},
    {"I Will Survive", 30},
    {"Crazy In Love", 31},
    {"Watermelon Sugar", 32}
};




// -----------------------------------------------------------------------------
// Variables globales
// -----------------------------------------------------------------------------
uint8_t musiqueActuelle = AUCUNE_MUSIQUE;
uint8_t volumeActuel = VOLUME_MAX;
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
    Serial.begin(115200);

    Serial1.begin(9600);

    delay(1000);

    if(!mp3.begin(Serial1))
    {
        Serial.println("DFPlayer non detecte");

        while(true)
        {
        }
    }

    Serial.println("DFPlayer detecte");

    mp3.volume(30);

    mp3.play(9);  // À MODIFIER ÇA C'EST UN TEST POUR VOIR SI ÇA FONCTIONNE

    /*for(int i = 1; i <= 32; i++)
    {
        Serial.print("Lecture piste ");
        Serial.println(i);

        mp3.play(i);

        delay(10000);
    }*/

}

// -----------------------------------------------------------------------------
// Fonction : Joue directement une chanson à partir de son numéro.
//
// Le numéro est basé sur l'ordre logique utilisé par le projet.
//
// Exemple :
// numeroMusique = 0 -> "Ca m'enerve"
// numeroMusique = 1 -> "Turn Down For What"
// numeroMusique = 31 -> "Watermelon Sugar"
// -----------------------------------------------------------------------------

/*void JouerMusiqueNumero(uint8_t numeroMusique)
{
    // Vérification des limites
    if(numeroMusique >= NB_MUSIQUES)
    {
        return;
    }

    // Met à jour la chanson active
    musiqueActuelle = numeroMusique;

    // Lance la lecture
    mp3.play(
        PLAYLIST[numeroMusique].numeroDfPlayer
    );

    musiqueEnCours = true;
}*/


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
static unsigned long dernierBouton = 0;
void ActualiserMusique()
{
    // Bouton suivant
    if(digitalRead(PIN_BOUTON_SUIVANT) == LOW)
    {
        if(millis() - dernierBouton > 250)
        {
            MusiqueSuivante();

            dernierBouton = millis();
        } // anti-rebond
    }

    // Bouton précédent
    if(digitalRead(PIN_BOUTON_PRECEDENT) == LOW)
    {
        if(millis() - dernierBouton > 250)
        {
            MusiquePrecedente();

            dernierBouton = millis();
        }

    }

    // Bouton lecture / pause
   if(digitalRead(PIN_BOUTON_PLAY_PAUSE) == LOW)
    {
    if(millis() - dernierBouton > 250)
        {
            if(musiqueEnCours)
         {
                PauseMusique();
            }
            else
            {
                JouerMusique();
            }

            dernierBouton = millis();
        }
    }
    // Volume +
    if(digitalRead(PIN_BOUTON_VOLUME_PLUS) == LOW)
    {
        if(millis() - dernierBouton > 250)
        {
            ModifierVolume(volumeActuel + 1);

            dernierBouton = millis();
        }

    }

    // Volume -
    if(digitalRead(PIN_BOUTON_VOLUME_MOINS) == LOW)
    {
        if(millis() - dernierBouton > 250)
        {
            ModifierVolume(volumeActuel - 1);

            dernierBouton = millis();
        }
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

    mp3.play(PLAYLIST[musiqueActuelle].numeroDfPlayer);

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
// Fonction : Indique si une musique joue en ce moment
// -----------------------------------------------------------------------------

bool MusiqueJoue()
{
    // Quand une piste se termine, le DFPlayer envoie un message.
    // available() ne bloque pas : il regarde seulement si un message est arrivé.
    if (mp3.available() && mp3.readType() == DFPlayerPlayFinished)
    {
        musiqueEnCours = false;
    }

    return musiqueEnCours;
}

// -----------------------------------------------------------------------------
// Fonction : Joue une chanson au hasard, jamais deux fois la même de suite (B5)
// -----------------------------------------------------------------------------

uint8_t JouerMusiqueAuHasard()
{
    // Nombre de chansons dans PLAYLIST (se met à jour tout seul si on en ajoute)
    const uint8_t nbPistes = sizeof(PLAYLIST) / sizeof(PLAYLIST[0]);

    // random(1, nbPistes + 1) donne un numéro de 1 à nbPistes
    uint8_t numero = random(1, nbPistes + 1);
    while (nbPistes > 1 && numero == musiqueActuelle)
    {
        numero = random(1, nbPistes + 1);   // même chanson que la dernière : on retire
    }

    musiqueActuelle = numero;               // 1 à nbPistes (comme dans musique.h)
    mp3.play(PLAYLIST[numero - 1].numeroDfPlayer);   // PLAYLIST commence à l'indice 0
    musiqueEnCours = true;

    return numero;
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
// Fonction : Fixe le volume du YX5300 au maximum.
// Le volume réel sera contrôlé par les haut-parleurs/amplificateur.
// -----------------------------------------------------------------------------

void ModifierVolume(uint8_t Pourcentage)
{
    int volume030;

    if(Pourcentage > 100)
    {
        Pourcentage = 100;
    }else if (Pourcentage < 0)
    {
        Pourcentage = 0;
    }

    volume030 = 0.3*Pourcentage;
    mp3.volume(volume030);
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

    return PLAYLIST[musiqueActuelle].titre;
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

/*
void ControleMusique(int NumPiste){

    static bool ons = false;
    uint8_t type = mp3.readType(); //a voir si ca fonctionne

    if (ons == false)
    {
        mp3.play(NumPiste);
        ons = true;
    }


    if (type == DFPlayerPlayFinished)
    {
        ArreterMusique();
        NumPiste++;
        ons = false;

    }

}*/
void ControleVolume(int volume)
{



}
