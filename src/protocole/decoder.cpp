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


// --- Variables globales ---

unsigned long dernierMessageMouvement = 0; // en millisecondes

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
        TraiterMessage(message);
    }

    VerifierSecuriteMouvement();
}

void TraiterMessage(const Message &message)
{
    switch (message.type)
    {
        case TYPE_VOLUME:
        ModifierVolume(message.contenu[0]);
        // TODO
        // changermusique(message.content)
        break;

    case TYPE_CHANSON:
        // TODO
        break;

    case TYPE_MOUVEMENT:
        // TODO
        break;

    case TYPE_CHOREGRAPHIE:
        // TODO
        break;

    case TYPE_BRAS:
        // TODO
        break;

    case TYPE_MODE:
        // TODO
        break;

    case TYPE_ARRET_URGENCE:
        // TODO
        break;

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
    // TODO : creerMessage(TYPE_ETAT_MUSIQUE, ...) puis envoyerMessage(Serial2, ...)
}
