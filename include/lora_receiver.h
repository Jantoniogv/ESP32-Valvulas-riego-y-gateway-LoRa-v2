/**
 * @file lora_receiver.h
 * @brief Comprobación no bloqueante del búfer de radio mediante eventos DIO0.
 * @details Inspecciona el estado del pin DIO0 para detectar la llegada de paquetes LoRa,
 *          los recupera utilizando la API de RadioLib y los transfiere al manejador de la red LoRa.
 */

#ifndef LORA_RECEIVER_H
#define LORA_RECEIVER_H

#include <Arduino.h>

#include "lora_init.h"
#include "lora_device_handler.h"

inline void check_lora_data()
{
    // Si DIO0 está activo (HIGH), RadioLib ha recibido una trama de radio
    if (digitalRead(LORA_DIO0) == HIGH)
    {
        uint8_t rx_buffer[64];
        size_t len = radio.getPacketLength();

        if (len > sizeof(rx_buffer))
        {
            len = sizeof(rx_buffer);
        }

        int state = radio.readData(rx_buffer, len);

        if (state == RADIOLIB_ERR_NONE)
        {
            float rssi = radio.getRSSI();
            process_lora_binary_packet(rx_buffer, len, (int)rssi);
        }
        else
        {
            write_log("RadioLib Gateway RX Error. Código: " + String(state));
        }

        // Re-armar modo receptor asíncrono
        radio.startReceive();
    }
}

#endif // LORA_RECEIVER_H