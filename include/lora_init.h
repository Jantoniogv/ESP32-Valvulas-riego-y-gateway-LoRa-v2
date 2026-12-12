/**
 * @file lora_init.h
 * @brief Inicialización de la interfaz SPI y transceptor RadioLib SX1278 para el Gateway.
 * @details Configura los pines SPI dedicados del ESP32 maestro, inicia el chip LoRa en 433 MHz
 *          y arma el modo de recepción asíncrono no bloqueante.
 */

#ifndef LORA_INIT_H
#define LORA_INIT_H

#include <Arduino.h>
#include <SPI.h>
#include <RadioLib.h>

#include "log.h"
#include "debug_utils.h"

// Pines de la interfaz SPI dedicados en el ESP32 Gateway
#define LORA_SCK 5   // GPIO SCK
#define LORA_MISO 19 // GPIO MISO
#define LORA_MOSI 27 // GPIO MOSI
#define LORA_CS 18   // Chip Select (NSS)
#define LORA_RST 23  // Reset físico
#define LORA_DIO0 26 // Interrupt DIO0

// Instanciación del módulo RadioLib
Module lora_module(LORA_CS, LORA_DIO0, LORA_RST, RADIOLIB_NC);
SX1278 radio = &lora_module;

void init_lora()
{
    SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_CS);

    // Inicializar radio: 433.0 MHz, BW 125 kHz, SF 9, CR 7, SyncWord 0x12, Potencia 10 dBm
    int state = radio.begin(433.0, 125.0, 9, 7, RADIOLIB_SX127X_SYNC_WORD, 10, 8, 0);

    if (state == RADIOLIB_ERR_NONE)
    {
        // Log para indicar que la inicialización de RadioLib fue exitosa
        write_log("RadioLib SX1278 en Gateway listo en 433 MHz.");
        DEBUG_PRINT("RadioLib SX1278 en Gateway listo en 433 MHz.");

        radio.startReceive(); // Activa modo escucha asíncrono
    }
    else
    {
        // Log de error crítico si la inicialización falla y detener el programa
        write_log("ERROR crítico al iniciar RadioLib en Gateway. Código: " + String(state));
        DEBUG_PRINT("ERROR crítico al iniciar RadioLib en Gateway. Código: " + String(state));

        while (1)
        {
            delay(1000);
        }
    }
}

#endif // LORA_INIT_H