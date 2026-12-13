/**
 * @file lora_send.h
 * @brief Formateo, inyección de CRC-16 y emisión de paquetes LoRa en el Gateway.
 * @details Calcula la firma CRC-16 sobre la trama saliente, envía los bytes mediante
 *          RadioLib y re-arma inmediatamente el receptor de radio.
 */

#ifndef LORA_SEND_H
#define LORA_SEND_H

#include <Arduino.h>
#include "lora_init.h"
#include "lora_protocol.h"
#include "crc16.h"
#include "log.h"
#include "debug_utils.h"

inline void send_lora_packet(lora_packet &packet)
{
    size_t payload_size = 0;

    if (packet.header.cmd_type == CMD_SET_OUTPUTS)
    {
        // Establece el tamaño del payload igual a la estructura que almacena el comando hacia el nodo
        payload_size = sizeof(lora_command_pozo_payload);
    }
    else if (packet.header.cmd_type == CMD_GET_STATUS)
    {
        // En caso de que la peticion sea de enviar el estado, el payload es cero
        payload_size = 0;
    }

    // 1. Inyectar CRC-16 sobre los datos de la trama
    uint8_t crc_buffer[sizeof(lora_packet)];
    memcpy(crc_buffer, &packet.header, size_lora_header_no_crc); // Copiar solo los primeros 3 bytes de la cabecera
    if (payload_size > 0)
    {
        memcpy(crc_buffer + size_lora_header_no_crc, &packet.payload, payload_size);
    }

    packet.header.crc16 = calculate_crc16(crc_buffer, size_lora_header_no_crc + payload_size);

    // 2. Determinar la longitud física exacta de la transmisión
    size_t total_length = sizeof(lora_header) + payload_size;

    // 3. Transmitir paquete por RadioLib
    int state = radio.transmit((uint8_t *)&packet, total_length);

    if (state == RADIOLIB_ERR_NONE)
    {
        // Log de depuración para indicar que la transmisión fue exitosa
        write_log("RadioLib TX OK -> Cmd: 0x" + String(packet.header.cmd_type, HEX) +
                  " | Dest: 0x" + String(packet.header.target_node, HEX) +
                  " | CRC16: 0x" + String(packet.header.crc16, HEX) +
                  " | Bytes: " + String(total_length));

        DEBUG_PRINT("RadioLib TX OK -> Cmd: 0x" + String(packet.header.cmd_type, HEX) +
                    " | Dest: 0x" + String(packet.header.target_node, HEX) +
                    " | CRC16: 0x" + String(packet.header.crc16, HEX) +
                    " | Bytes: " + String(total_length));
    }
    else
    {
        // Log de depuración para indicar que hubo un error durante la transmisión
        write_log("RadioLib TX ERROR al transmitir. Código: " + String(state));
        DEBUG_PRINT("RadioLib TX ERROR al transmitir. Código: " + String(state));
    }

    // 4. Re-armar el receptor de radio
    radio.startReceive();
}

#endif // LORA_SEND_H