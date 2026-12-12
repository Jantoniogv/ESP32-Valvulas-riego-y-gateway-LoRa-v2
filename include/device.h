/**
 * @file device.h
 * @brief Estructuras de datos locales para almacenar el estado global de toda la red.
 * @details Almacena las variables de estado del Nodo Pozo y del Nodo Depósito, así como los
 *          topics de MQTT utilizados para la interacción con Home Assistant.
 */

#ifndef DEVICE_H
#define DEVICE_H

#include <Arduino.h>
#include "log.h"
#include "debug_utils.h"

// Pines de los reles de las electrovalvulas
#define EV_CASA_ON 25
#define EV_CASA_OFF 1

#define EV_GALO_BAJO_SEC_1_ON 22
#define EV_GALO_BAJO_SEC_1_OFF 21

#define EV_GALO_BAJO_SEC_2_ON 12
#define EV_GALO_BAJO_SEC_2_OFF 13

#define EV_GALO_BAJO_SEC_3_ON 15
#define EV_GALO_BAJO_SEC_3_OFF 2

// Estado cached del nodo pozo
struct pozo_state_t
{
    bool motor = false;
    bool ev_dep_galo_bajo = false;
    bool ev_dep_huerto = false;
    bool ev_era = false;
    bool dev_fan = false;
    uint16_t motor_current = 0;
    int8_t rssi = 0;
};

// Estado cached del nodo riego
struct riego_state_t
{
    bool ev_sec1 = false;
    bool ev_sec2 = false;
    bool ev_sec3 = false;
    bool ev_casa = false;
};

// Estado cached del nodo abono
struct abono_state_t
{
    bool ev_abono = false;
    bool bomba_abono = false;
    int8_t rssi = 0;
};

// Estado cached del nodo deposito
struct deposito_state_t
{
    uint8_t level = 0;
    uint16_t battery_mv = 0;
    int8_t rssi = 0;
};

// Instancias globales de estado almacenado en el Gateway
extern pozo_state_t pozo_state;
extern riego_state_t riego_state;
extern abono_state_t abono_state;
extern deposito_state_t deposito_galo_bajo_state;
extern deposito_state_t deposito_huerto_state;

void initPinDevice()
{
    // Inicializar electrovalvula de la casa
    pinMode(EV_CASA_ON, OUTPUT);
    digitalWrite(EV_CASA_ON, HIGH);

    pinMode(EV_CASA_OFF, OUTPUT);
    digitalWrite(EV_CASA_OFF, HIGH);

    // Inicializar electrovalvula sector 1
    pinMode(EV_GALO_BAJO_SEC_1_ON, OUTPUT);
    digitalWrite(EV_GALO_BAJO_SEC_1_ON, HIGH);

    pinMode(EV_GALO_BAJO_SEC_1_OFF, OUTPUT);
    digitalWrite(EV_GALO_BAJO_SEC_1_OFF, HIGH);

    // Inicializar electrovalvula sector 2
    pinMode(EV_GALO_BAJO_SEC_2_ON, OUTPUT);
    digitalWrite(EV_GALO_BAJO_SEC_2_ON, HIGH);

    pinMode(EV_GALO_BAJO_SEC_2_OFF, OUTPUT);
    digitalWrite(EV_GALO_BAJO_SEC_2_OFF, HIGH);

    // Inicializar electrovalvula sector 3
    pinMode(EV_GALO_BAJO_SEC_3_ON, OUTPUT);
    digitalWrite(EV_GALO_BAJO_SEC_3_ON, HIGH);

    pinMode(EV_GALO_BAJO_SEC_3_OFF, OUTPUT);
    digitalWrite(EV_GALO_BAJO_SEC_3_OFF, HIGH);

    // Escribe en el log inicializacion de los pines
    DEBUG_PRINT("Pines de las electrovalvulas inicializados...");
    write_log("Pines de las electrovalvulas inicializados...");
}

#endif // DEVICE_H