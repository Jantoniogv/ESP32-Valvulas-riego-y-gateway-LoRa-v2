/**
 * @file device_lora_handler.h
 * @brief Decodificación y enrutamiento de datos LoRa recibidos hacia MQTT.
 * @details Valida la firma CRC-16 de las respuestas recibidas desde el Nodo Pozo y
 *          Nodo Depósito, actualiza la estructura global de datos de 'device.h' y
 *          ordena la publicación de los nuevos estados hacia Home Assistant.
 */

#ifndef DEVICE_LORA_HANDLER_H
#define DEVICE_LORA_HANDLER_H

#include <Arduino.h>

#include "device.h"
#include "lora_protocol.h"
#include "crc16.h"
#include "mqtt_handler.h"
#include "log.h"
#include "debug_utils.h"

void process_lora_binary_packet(uint8_t *buffer, size_t len, int rssi)
{
    if (len < sizeof(lora_header))
    {
        write_log("Gateway LoRa Err: Trama más pequeña que la cabecera.");
        return;
    }

    lora_packet *rx_packet = (lora_packet *)buffer;
    size_t payload_size = len - sizeof(lora_header);

    // 1. Validar integridad CRC-16
    uint8_t crc_buffer[sizeof(lora_packet)];
    memcpy(crc_buffer, &rx_packet->header, size_lora_header_no_crc);
    if (payload_size > 0)
    {
        memcpy(crc_buffer + size_lora_header_no_crc, &rx_packet->payload, payload_size);
    }

    uint16_t computed_crc = calculate_crc16(crc_buffer, size_lora_header_no_crc + payload_size);
    if (computed_crc != rx_packet->header.crc16)
    {
        // Log de error y depuración para indicar que la firma CRC-16 es inválida
        write_log("Gateway LoRa Err: CRC-16 inválido. Trama descartada.");
        DEBUG_PRINT("Gateway LoRa Err: CRC-16 inválido. Trama descartada.");

        return;
    }

    // 2. Verificar que el destino de la respuesta sea el Gateway
    if (rx_packet->header.target_node != NODE_MASTER)
    {
        return;
    }

    // 3. Procesar respuestas enviadas por el NODO POZO
    if (rx_packet->header.sender_node == NODE_POZO && rx_packet->header.cmd_type == RESP_STATUS)
    {
        uint8_t states = rx_packet->payload.status.current_state_mask;

        // Actualizar los estados del nodo pozo con los datos recibidos
        pozo_state.motor = (states & (1 << 0));
        pozo_state.ev_dep_galo_bajo = (states & (1 << 1));
        pozo_state.ev_dep_huerto = (states & (1 << 2));
        pozo_state.ev_era = (states & (1 << 3));
        pozo_state.dev_fan = (states & (1 << 4));
        pozo_state.motor_current = rx_packet->payload.status.current_motor_a;
        pozo_state.rssi = (int8_t)rssi;

        // Log de depuración para indicar que se recibieron los estados del nodo pozo
        write_log("LoRa RX Pozo -> Corriente: " + String(pozo_state.motor_current) + " A\n" +
                  "Estado motor: " + String(pozo_state.motor) + "\n" +
                  "EV Galo Bajo: " + String(pozo_state.ev_dep_galo_bajo) + "\n" +
                  "EV Huerto: " + String(pozo_state.ev_dep_huerto) + "\n" +
                  "EV Era: " + String(pozo_state.ev_era) + "\n" +
                  "Fan: " + String(pozo_state.dev_fan) +
                  "RSSI: " + String(rssi) + " dBm\n");

        // Publicar estados actualizados en Home Assistant
        mqtt_publish_pozo_states();
    }

    // 4. Procesar respuestas enviadas por el NODO ABONO
    if (rx_packet->header.sender_node == NODE_ABONO && rx_packet->header.cmd_type == RESP_STATUS)
    {
        uint8_t states = rx_packet->payload.abono.current_state_mask;

        // Actualizar los estados del nodo abono con los datos recibidos
        abono_state.ev_abono = (states & (1 << 0));
        abono_state.bomba_abono = (states & (1 << 1));
        abono_state.rssi = (int8_t)rssi;

        // Log de depuración para indicar que se recibieron los estados del nodo abono
        write_log("LoRa RX Abono -> Estado EV Abono: " + String(abono_state.ev_abono) + "\n" +
                  "Estado Bomba Abono: " + String(abono_state.bomba_abono) + "\n" +
                  "RSSI: " + String(rssi) + " dBm\n");

        // Publicar estados actualizados en Home Assistant
        mqtt_publish_abono_galo_bajo_states();
    }

    // 5. Procesar respuestas enviadas por el NODO DEPÓSITO_GALO_BAJO
    if (rx_packet->header.sender_node == NODE_DEPOSITO_GALO_BAJO && rx_packet->header.cmd_type == RESP_STATUS)
    {
        // Actualizar los estados del depósito galo bajo con los datos recibidos
        deposito_galo_bajo_state.level = rx_packet->payload.deposito_galo_bajo.level;
        deposito_galo_bajo_state.battery_mv = rx_packet->payload.deposito_galo_bajo.battery_mv;
        deposito_galo_bajo_state.rssi = (int8_t)rssi;

        // Log de depuración para indicar que se recibieron los niveles del nodo depósito galo bajo
        write_log("LoRa RX Depósito -> Galo: " + String(deposito_galo_bajo_state.level) +
                  "% | Huerto: " + String(deposito_huerto_state.level) +
                  "% | RSSI: " + String(rssi) + " dBm");

        // Publicar niveles de depósito actualizados en Home Assistant
        mqtt_publish_deposito_galo_bajo_states();
    }

    // 6. Procesar respuestas enviadas por el NODO DEPÓSITO_HUERTO
    if (rx_packet->header.sender_node == NODE_DEPOSITO_HUERTO && rx_packet->header.cmd_type == RESP_STATUS)
    {
        // Actualizar los estados del depósito huerto con los datos recibidos
        deposito_huerto_state.level = rx_packet->payload.deposito_huerto.level;
        deposito_huerto_state.battery_mv = rx_packet->payload.deposito_huerto.battery_mv;
        deposito_huerto_state.rssi = (int8_t)rssi;

        // Log de depuración para indicar que se recibieron los niveles del nodo depósito huerto
        write_log("LoRa RX Depósito -> Galo: " + String(deposito_galo_bajo_state.level) +
                  "% | Huerto: " + String(deposito_huerto_state.level) +
                  "% | RSSI: " + String(rssi) + " dBm");

        // Publicar niveles de depósito actualizados en Home Assistant
        mqtt_publish_deposito_huerto_states();
    }
}

#endif // DEVICE_LORA_HANDLER_H