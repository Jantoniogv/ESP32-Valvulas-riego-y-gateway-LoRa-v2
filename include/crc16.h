/**
 * @file crc16.h
 * @brief Módulo de cálculo e inspección de integridad de datos mediante algoritmo CRC-16.
 * @details Este archivo proporciona una función en línea para calcular un código de redundancia
 *          cíclica (CRC-16/MODBUS) sin el uso de tablas estáticas en memoria RAM/Flash, ahorrando
 *          espacio y añadiendo solo 2 bytes a cada trama LoRa para detectar corrupción de datos.
 */

#ifndef CRC16_H
#define CRC16_H

#include <Arduino.h>

// Calcula el código CRC-16 de un bloque de memoria contiguo (algoritmo polinómico 0xA001)
inline uint16_t calculate_crc16(const uint8_t *data, size_t length)
{
    uint16_t crc = 0xFFFF; // Valor inicial estándar MODBUS

    for (size_t i = 0; i < length; i++)
    {
        crc ^= data[i]; // XOR byte actual
        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (crc & 0x0001)
            {
                // Si el LSB es 1, desplaza y aplica el polinomio generador
                crc = (crc >> 1) ^ 0xA001;
            }
            else
            {
                // Si el LSB es 0, solo desplaza
                crc >>= 1;
            }
        }
    }
    return crc;
}

#endif // CRC16_H