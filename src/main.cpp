#include <Arduino.h>
#include <LibRobus.h>
#include <protocole/protocole.h>
#include <bras-robotique/bras-robotique.h>
#include <microphone/microphone.h>
#include <mouvement/mouvement.h>
#include <protocole/decoder.h>
#include

#define PORT_ESP Serial2   // D16 (TX2) / D17 (RX2), connecteur J14

// LibRobus appelle serialEvent2() -> BT_func (NULL par défaut) dès qu'un octet
// arrive sur Serial2 : sans ce callback vide, le Mega redémarre.
static void IgnorerBluetooth() {}

void setup()
{
    Serial.begin(115200);          // moniteur série USB
    PORT_ESP.begin(VITESSE_UART);
    BLUETOOTH_setCallback(IgnorerBluetooth);
    Serial.println("Mega : test liaison ESP32");
}

void loop()
{
    Message message;
    delay(1000);
    Serial.print("rien recu");
    while (lireMessage(PORT_ESP, message))
    {
        Serial.print("<- reçu  type=");
        Serial.print(message.type);
        Serial.print(" seq=");
        Serial.print(message.sequence);
        Serial.print(" contenu[0]=");
        Serial.println(message.contenu[0]);

        // On renvoie un écho : la séquence reçue dans contenu[0]
        uint8_t donnees[1] = { message.sequence };
        envoyerMessage(PORT_ESP, creerMessage(TYPE_ETAT_MUSIQUE, donnees, 1));
    }
}
