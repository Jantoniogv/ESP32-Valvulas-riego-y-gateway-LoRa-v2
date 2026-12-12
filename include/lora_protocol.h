/**
 * @file lora_protocol.h
 * @brief Definición del protocolo de comunicación binaria empaquetada para la red LoRa.
 * @details Contiene la especificación de direcciones de red para Gateway, Pozo y Depósito,
 *          los opcodes de comando/respuesta y las estructuras C++ empaquetadas con __attribute__((packed))
 *          para minimizar el Airtime en la banda de 433 MHz.
 */

#ifndef LORA_PROTOCOL_H
#define LORA_PROTOCOL_H

#include <Arduino.h>

// Direccionamiento de nodos en la red privada
#define NODE_MASTER 0x00             // Estación base / Gateway central (Este Dispositivo)
#define NODE_POZO 0x01               // Nodo terminal aaseta del pozo
#define NODE_ABONO 0x02              // Nodo terminal abono
#define NODE_DEPOSITO_GALO_BAJO 0x03 // Nodo terminal nivel deposito galo bajo
#define NODE_DEPOSITO_HUERTO 0x04    // Nodo terminal nivel deposito huerto

// Códigos de operación (Opcodes)
#define CMD_SET_OUTPUTS 0x10 // Orden de la central: Conmutar actuadores/relés
#define CMD_GET_STATUS 0x11  // Petición de la central: Solicitar reporte inmediato
#define RESP_STATUS 0x20     // Respuesta de alguno de los nodos: Reporte de estado y telemetría

// Cabecera binaria con CRC-16 (Total: 5 bytes)
struct __attribute__((packed)) lora_header
{
    uint8_t target_node; // ID del nodo destinatario
    uint8_t sender_node; // ID del nodo emisor
    uint8_t cmd_type;    // Identificador de comando / tipo de mensaje
    uint16_t crc16;      // Firma de integridad CRC-16
};

// Tamaño de la cabecera sin el CRC-16
uint8_t size_lora_header_no_crc = sizeof(lora_header) - sizeof(uint16_t);

// Payload de comando para actuadores (Total: 2 bytes)
struct __attribute__((packed)) lora_command_payload
{
    // Bitmask de actuadores: Bit 0 = Motor | Bit 1 = EV Galo | Bit 2 = EV Huerto | Bit 3 = EV Casa | Bit 4 = Fan
    uint8_t device_mask;
    uint8_t state_mask; // Estado objetivo (1 = Activar/ON, 0 = Desactivar/OFF)
};

// Payload de respuesta de estados y telemetría del nodo pozo (Total: 4 bytes)
struct __attribute__((packed)) lora_status_payload_pozo
{
    uint8_t current_state_mask; // Bitmask del estado real actual de los relés
    uint16_t current_motor_a;   // Lectura RMS del sensor de corriente en A
};

// Payload de respuesta de estados y telemetría del nodo abono (Total: 2 bytes)
struct __attribute__((packed)) lora_status_payload_abono
{
    uint8_t current_state_mask; // Bitmask del estado real actual de los relés
    int8_t rssi;                // Potencia de señal LoRa recibida (dBm)
};

// Payload de respuesta de niveles del Depósito (Total: 4 bytes)
struct __attribute__((packed)) lora_deposito_payload
{
    uint8_t level;       // Nivel de agua Depósito Galo Bajo (%)
    uint16_t battery_mv; // Tensión de batería en milivoltios (V)
    int8_t rssi;         // Potencia de señal LoRa recibida (dBm)
};

// Trama unificada para recepción y transmisión por radio
struct __attribute__((packed)) lora_packet
{
    lora_header header;
    union
    {
        lora_command_payload command;
        lora_status_payload_pozo status;
        lora_status_payload_abono abono;
        lora_deposito_payload deposito_galo_bajo;
        lora_deposito_payload deposito_huerto;
    } payload;
};

#endif // LORA_PROTOCOL_H