/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    decoder.cpp
 *  @brief   Réception des messages de l'ESP32 et exécution des commandes.
 *
 *  @details Code des fonctions déclarées dans decoder.h.
 *           Les explications (paramètres, retour) sont dans le .h.
 *
 *  @author  Samit Adelyar
 *  @date    2026-12-06
 * ============================================================================
 */

#include <protocole/decoder.h>
#include <protocole/protocole.h>
#include <bras-robotique/bras-robotique.h>

// --- Variables globales ---

unsigned long dernierMessageMouvement = 0; // en millisecondes
ModeRobot modeRobot = MODE_MANUEL;
bool arretUrgence = false;
bool interrompreChoregraphie = false;

// LibRobus réserve Serial2 au Bluetooth : dès qu'un octet arrive, elle appelle
// serialEvent2() -> BT_func, qui vaut NULL par défaut (le Mega redémarrerait).
// Ce callback vide ne lit rien : les octets restent pour lireMessage().
static void IgnorerBluetooth() {}

void DecoderInit()
{
    // Serial2 (connecteur J14 « UART2 5V ») :
    //   D16 (TX2) -> ESP32 GPIO16 (RX), via diviseur 1k/2k (ESP32 en 3,3 V)
    //   D17 (RX2) <- ESP32 GPIO17 (TX)
    // Même vitesse que l'ESP32 (VITESSE_UART vient de protocole.h).
    // Ne pas appeler BluetoothInit() : elle ouvre Serial2 à une autre vitesse.
    Serial2.begin(VITESSE_UART);
    BLUETOOTH_setCallback(IgnorerBluetooth);
}

void ActualiserDecoder()
{
    Message message;

    // Traite tous les messages complets déjà arrivés.
    // lireMessage() ne bloque pas : elle renvoie false dès qu'il n'y a
    // plus de message entier, le reste attend le prochain tour de loop().
    while (lireMessage(Serial2, message))
    {
        Serial.print("Type: ");
        Serial.print(static_cast<int>(message.type));

        Serial.print(" | Valeur: ");
        Serial.println(message.contenu[0]);
        
        TraiterMessage(message);
    }

    VerifierSecuriteMouvement();
}

void TraiterMessage(const Message &message)
{
    switch (message.type)
    {
        case TYPE_VOLUME:
            ReglerVolume(message.contenu[0]);
            break;
        case TYPE_DOWN_VOLUME:
            BaisserVolume();
            break;
        case TYPE_UP_VOLUME:
            MonterVolume();
            break;
        case TYPE_PAUSE_PLAY:
            if (message.contenu[0] == 1)
            {
                PauseMusique();
                interrompreChoregraphie = true; // la danse en cours s'arrête
            }
            else
            {
                ReprendreMusique();
            }
            break;
        case TYPE_SELECT_SONG:
        {
            // Accolades obligatoires : une variable déclarée dans un case
            // sans bloc fait sauter les case suivants (bogue -fpermissive).
            uint8_t chanson = message.contenu[0] - 1;
            JouerMusique(chanson);
            break;
        }
        case TYPE_NEXT_SONG:
            MusiqueSuivante();
            break;
        case TYPE_PREVIOUS_SONG:
            MusiquePrecedente();
            break;
        case TYPE_SWITCH_MODE:
            // La manette envoie la position de son interrupteur (1 = manuel,
            // 0 = automatique) : on la recopie au lieu de basculer, pour que
            // le robot reste synchronisé même si un message se perd.
            modeRobot = (message.contenu[0] != 0) ? MODE_MANUEL : MODE_AUTOMATIQUE;
            stopMotors();
            break;
        case TYPE_MOVEMENT:
            Serial.print("-> mouvement_manuellement(");
            Serial.print(message.contenu[0]);
            Serial.println(")");
            mouvement_manuellement((int) message.contenu[0]);
            dernierMessageMouvement = millis();
            break;
        case TYPE_STOP_URGENCE:
            arretUrgence = true;
            stopMotors();
            break;
        case TYPE_START_67:
            stopMotors();
            Serial.print("-> start 67");
            Spam67(DUREE_SPAM_67_MS);
        default:
        // Type inconnu : on ignore le message
            break;
    }
}

void VerifierSecuriteMouvement()
{
    // TODO : si millis() - dernierMessageMouvement > DELAI_SECURITE_MOUVEMENT_MS,
    //        arrêter les moteurs
}

void EnvoyerEtatMusique()
{
    // Dernier état envoyé (-1 = rien envoyé encore, pour envoyer au 1er appel)
    static int16_t dernierEtatEnvoye = -1;

    uint8_t etat = (uint8_t) MusiqueJoue() + 1;
    if (etat == dernierEtatEnvoye)
    {
        return; // pas de changement : on n'inonde pas Serial2
    }
    dernierEtatEnvoye = etat;

    Message message = creerMessage(TYPE_ETAT_MUSIQUE, &etat, sizeof(etat));
    envoyerMessage(Serial2, message);
}
