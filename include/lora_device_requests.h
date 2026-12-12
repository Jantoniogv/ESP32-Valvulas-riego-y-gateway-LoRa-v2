/**
 * @file device_lora_request.h
 * @brief Gestiona las peticiones get y set hacia los nodos LoRa.
 * @details La funcion get al pasarle el id de un nodo LoRa, pide el estado de todos los sensores y actuadores de ese nodo.
 * Y la funcion set al pasarle el id del nodo LoRa, la mascara del dispositivo y la del estado, le manda el comando que debe
 * dicho nodo.
 */

#ifndef DEVICE_LORA_REQUESTS_H
#define DEVICE_LORA_REQUESTS_H

#include <Arduino.h>

#include "device.h"
#include "lora_protocol.h"
#include "lora_send.h"
#include "log.h"

// Funcion get LoRa
void get_lora_status_node(uint8_t node_id)
{
    lora_packet tx_packet;
    tx_packet.header.target_node = node_id;
    tx_packet.header.sender_node = NODE_MASTER;
    tx_packet.header.cmd_type = CMD_GET_STATUS;

    // Enviar orden inmediata por radio LoRa
    send_lora_packet(tx_packet);
}
// Funcion set LoRa
void set_lora_commands_node(uint8_t node_id, uint8_t device_mask, uint8_t state_mask)
{
    // Construir paquete LoRa CMD_SET_OUTPUTS dirigido al nodo especificado
    lora_packet tx_packet;
    tx_packet.header.target_node = node_id;
    tx_packet.header.sender_node = NODE_MASTER;
    tx_packet.header.cmd_type = CMD_SET_OUTPUTS;

    tx_packet.payload.command.device_mask = device_mask;
    tx_packet.payload.command.state_mask = state_mask;

    // Enviar orden inmediata por radio LoRa
    send_lora_packet(tx_packet);
}

#endif // DEVICE_LORA_REQUESTS_H