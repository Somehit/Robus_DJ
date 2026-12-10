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
static bool lecteurDetecte = false; // false : le DFPlayer n'a pas répondu au démarrage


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
    // Serial (moniteur) est déjà démarré à 9600 par BoardInit() : ne pas le
    // redémarrer à une autre vitesse, sinon le moniteur devient illisible.
    Serial1.begin(9600);

    // Après une mise sous tension, le DFPlayer met 1,5 à 3 s à démarrer :
    // on réessaie pendant DELAI_DEMARRAGE_DFPLAYER_MS au lieu d'un seul essai.
    const unsigned long DELAI_DEMARRAGE_DFPLAYER_MS = 4000;
    unsigned long debut = millis();
    delay(1000);
    lecteurDetecte = mp3.begin(Serial1);
    while (!lecteurDetecte && millis() - debut < DELAI_DEMARRAGE_DFPLAYER_MS)
    {
        delay(500);
        lecteurDetecte = mp3.begin(Serial1);
    }
    if(!lecteurDetecte)
    {
        // On ne bloque pas le robot : il peut encore danser sans musique.
        Serial.println("[ERREUR] DFPlayer non detecte : pas de musique");
        return;
    }

    Serial.println("[OK] DFPlayer detecte");

    mp3.volume(30);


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

void JouerMusiqueNumero(uint8_t numeroMusique)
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

    musiqueEnCours = lecteurDetecte;  // sans DFPlayer, aucune musique ne joue
}


// -----------------------------------------------------------------------------
// Fonctionnalité des boutons
// --------------------------------------------------------------------

void ReglerVolume(uint8_t pourcentage)
{
    uint8_t pourcAjustee = (pourcentage > 100) ? 100 : pourcentage;

    float ratioPerceptuel = sqrt(pourcAjustee / 100.0f);
    int volume030 = static_cast<int>(round(30.0f * ratioPerceptuel));

    if (volume030 < 0) volume030 = 0;
    if (volume030 > 30) volume030 = 30;

    volumeActuel = pourcAjustee;
    mp3.volume(volume030);
}


// -----------------------------------------------------------------------------
// Fonction : Lecture d'une chanson sélectionnée
// -----------------------------------------------------------------------------

void JouerMusique(uint8_t numero)
{
    if(numero >= NB_MUSIQUES)
    {
        return;
    }

    musiqueActuelle = numero;

    mp3.play(
        PLAYLIST[numero].numeroDfPlayer
    );

    musiqueEnCours = lecteurDetecte;  // sans DFPlayer, aucune musique ne joue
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
    // Rien n'a encore joué : on lance une chanson au hasard
    if(musiqueActuelle == AUCUNE_MUSIQUE)
    {
        JouerMusiqueAuHasard();
        return;
    }

    mp3.start();

    musiqueEnCours = lecteurDetecte;  // sans DFPlayer, aucune musique ne joue
}

// -----------------------------------------------------------------------------
// Fonction : Indique si une musique joue en ce moment
// -----------------------------------------------------------------------------

static bool pisteVientDeFinir = false;
bool MusiqueJoue()
{
    // Quand une piste se termine, le DFPlayer envoie un message.
    // available() ne bloque pas : il regarde seulement si un message est arrivé.
    if (mp3.available() && mp3.readType() == DFPlayerPlayFinished)
    {
        musiqueEnCours = false;
        pisteVientDeFinir = true;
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

    // random(nbPistes) donne un numéro de 0 à nbPistes - 1
    uint8_t numero = random(nbPistes);
    while (nbPistes > 1 && numero == musiqueActuelle)
    {
        numero = random(nbPistes);   // même chanson que la dernière : on retire
    }

    JouerMusique(numero);
    return numero;
}

// -----------------------------------------------------------------------------
// Fonction : Chanson suivante
// -----------------------------------------------------------------------------

uint8_t MusiqueSuivante()
{
    // Après la dernière (ou si rien ne jouait), on revient à la première
    uint8_t numero = 0;
    if(musiqueActuelle != AUCUNE_MUSIQUE && musiqueActuelle < NB_MUSIQUES - 1)
    {
        numero = musiqueActuelle + 1;
    }

    JouerMusique(numero);
    return numero;
}

// -----------------------------------------------------------------------------
// Fonction : Chanson précédente
// -----------------------------------------------------------------------------

uint8_t MusiquePrecedente()
{
    // Avant la première (ou si rien ne jouait), on va à la dernière
    uint8_t numero = NB_MUSIQUES - 1;
    if(musiqueActuelle != AUCUNE_MUSIQUE && musiqueActuelle > 0)
    {
        numero = musiqueActuelle - 1;
    }

    JouerMusique(numero);
    return numero;
}

// -----------------------------------------------------------------------------
// Fonction : Fixe le volume du YX5300 au maximum.
// Le volume réel sera contrôlé par les haut-parleurs/amplificateur.
// -----------------------------------------------------------------------------

void ModifierVolume(uint8_t Pourcentage)
{
    // uint8_t ne peut pas être négatif : on limite seulement le haut
    if(Pourcentage > 100)
    {
        Pourcentage = 100;
    }

    volumeActuel = Pourcentage;          // pour MonterVolume / BaisserVolume
    mp3.volume((30 * Pourcentage) / 100); // le lecteur va de 0 à 30
}


// -----------------------------------------------------------------------------
// Fonction : Retourne le titre courant affiché à l'écran LCD
// -----------------------------------------------------------------------------

const char* TitreMusique(uint8_t numero)
{
    if(numero >= NB_MUSIQUES)
    {
        return "";
    }

    return PLAYLIST[numero].titre;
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



uint8_t MonterVolume()
{
    if(volumeActuel + PAS_VOLUME > 100)
    {
        volumeActuel = 100;
    }
    else
    {
        volumeActuel += PAS_VOLUME;
    }

    ReglerVolume(volumeActuel);

    return volumeActuel;
}

uint8_t BaisserVolume()
{
    if(volumeActuel < PAS_VOLUME)
    {
        volumeActuel = 0;
    }
    else
    {
        volumeActuel -= PAS_VOLUME;
    }

    ReglerVolume(volumeActuel);

    return volumeActuel;
}

bool MusiqueTerminee()
{
    MusiqueJoue(); // Met à jour musiqueEnCours et pisteVientDeFinir

    bool fini = pisteVientDeFinir;
    pisteVientDeFinir = false; // Réinitialise le drapeau

    return fini;
}
