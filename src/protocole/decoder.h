/**
 * ============================================================================
 *  Robot DJ — Projet de session S1 (Robus)
 * ============================================================================
 *  @file    decoder.h
 *  @brief   Réception des messages de l'ESP32 et exécution des commandes.
 *
 *  @details La manette envoie ses messages à l'ESP32 du robot (ESP-NOW), qui
 *           les relaie ici par UART (Serial2). Ce module lit ces messages et
 *           appelle la fonction qui correspond à chaque type. Il renvoie aussi
 *           l'état de la musique à la manette pour son LCD.
 *
 *           Le format des messages est défini dans protocole.h (identique sur
 *           les 3 cartes).
 *
 *  @author  Samit Adelyar
 *  @date    2026-12-06
 * ============================================================================
 */

#ifndef DECODER_H
#define DECODER_H

#include <config.h>
#include <protocole/protocole.h>
#include <musique/musique.h>
#include <mouvement/mouvement.h>

// Arrêt des moteurs si aucun TYPE_MOUVEMENT n'arrive pendant ce délai
const unsigned long DELAI_SECURITE_MOUVEMENT_MS = 300;

// Mode du robot : manuel (manette) ou automatique (danses en boucle)
enum ModeRobot : uint8_t { MODE_MANUEL, MODE_AUTOMATIQUE };

// Changées par TraiterMessage(), lues par loop() et par les chorégraphies.
// Le décodeur ne lance jamais une danse lui-même : il change seulement l'état.
extern ModeRobot modeRobot;
extern bool arretUrgence;

// Mis à true quand la manette envoie "pause" : la chorégraphie en cours
// s'arrête. Remis à false par loop() avant chaque nouvelle chorégraphie.
extern bool interrompreChoregraphie;

/** @brief Démarre la liaison série avec l'ESP32 (à appeler après BoardInit()). */
void DecoderInit();

/**
 * @brief Lit les messages reçus de l'ESP32 et les exécute, sans bloquer.
 *        À appeler dans loop().
 */
void ActualiserDecoder();

/**
 * @brief Fait l'action qui correspond à un message reçu.
 * @param message Message valide reçu de l'ESP32.
 */
void TraiterMessage(const Message &message);

/**
 * @brief Arrête les moteurs si aucun TYPE_MOUVEMENT n'est arrivé depuis
 *        DELAI_SECURITE_MOUVEMENT_MS.
 */
void VerifierSecuriteMouvement();

/**
 * @brief Envoie l'état de la musique à l'ESP32 (TYPE_ETAT_MUSIQUE), seulement
 *        quand il change. À appeler dans loop().
 */
void EnvoyerEtatMusique();

#endif
