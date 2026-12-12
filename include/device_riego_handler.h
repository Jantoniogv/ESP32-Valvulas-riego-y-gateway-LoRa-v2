#ifndef _DEVICE_RIEGO_HANDLER_H_
#define _DEVICE_RIEGO_HANDLER_H_

#include <Arduino.h>

#include "device.h"
#include "mqtt_devices_topics.h"
#include "log.h"
#include "mqtt_handler.h"
#include "debug_utils.h"

// Tiempo de retardo para activar o desactivar las electrovalvulas (en milisegundos)
#define TIME_DELAY_ELEC_VAL 200

void device_riego_handler(String device, String cmd)
{
    String send_state = "";

    // Comprueba si es la electrovalvula de la casa y pasa los datos a la funcion
    // que se encarga de activar o desactivar la electrovalvula
    if (device == MQTT_TOPIC_CMD_RIEGO_EV_CASA)
    {
        // Finaliza la conexion LoRa a fin de evitar las interferencias con las bobinas de las electrovalvulas que se producen en pruebas
        // end_lora();

        // Control riego huerto
        if (cmd == MQTT_PAYLOAD_ON_STATE && riego_state.ev_casa == false)
        {
            DEBUG_PRINT("Electrovalvula_casa=ON");

            digitalWrite(EV_CASA_ON, LOW);
            vTaskDelay(pdMS_TO_TICKS(TIME_DELAY_ELEC_VAL));
            digitalWrite(EV_CASA_ON, HIGH);

            riego_state.ev_casa = true;
        }
        else if (cmd == MQTT_PAYLOAD_OFF_STATE)
        {
            DEBUG_PRINT("Electrovalvula_casa=OFF");

            digitalWrite(EV_CASA_OFF, LOW);
            vTaskDelay(pdMS_TO_TICKS(TIME_DELAY_ELEC_VAL));
            digitalWrite(EV_CASA_OFF, HIGH);

            riego_state.ev_casa = false;
        }
    }

    // Comprueba si es la electrovalvula del sector 1 de galo bajo y pasa los datos a la funcion
    // que se encarga de activar o desactivar la electrovalvula
    if (device == MQTT_TOPIC_CMD_RIEGO_EV_SEC1)
    {
        // Finaliza la conexion LoRa a fin de evitar las interferencias con las bobinas de las electrovalvulas que se producen en pruebas
        // end_lora();

        // Control riego huerto
        if (cmd == MQTT_PAYLOAD_ON_STATE && riego_state.ev_sec1 == false)
        {
            DEBUG_PRINT("Electrovalvula_sec1=ON");

            digitalWrite(EV_GALO_BAJO_SEC_1_ON, LOW);
            vTaskDelay(pdMS_TO_TICKS(TIME_DELAY_ELEC_VAL));
            digitalWrite(EV_GALO_BAJO_SEC_1_ON, HIGH);

            riego_state.ev_sec1 = true;
        }
        else if (cmd == MQTT_PAYLOAD_OFF_STATE)
        {
            DEBUG_PRINT("Electrovalvula_sec1=OFF");

            digitalWrite(EV_GALO_BAJO_SEC_1_OFF, LOW);
            vTaskDelay(pdMS_TO_TICKS(TIME_DELAY_ELEC_VAL));
            digitalWrite(EV_GALO_BAJO_SEC_1_OFF, HIGH);

            riego_state.ev_sec1 = false;
        }
    }

    // Comprueba si es la electrovalvula del sector 2 de galo bajo y pasa los datos a la funcion
    // que se encarga de activar o desactivar la electrovalvula
    if (device == MQTT_TOPIC_CMD_RIEGO_EV_SEC2)
    {
        // Finaliza la conexion LoRa a fin de evitar las interferencias con las bobinas de las electrovalvulas que se producen en pruebas
        // end_lora();

        // Control riego huerto
        if (cmd == MQTT_PAYLOAD_ON_STATE && riego_state.ev_sec2 == false)
        {
            DEBUG_PRINT("Electrovalvula_sec2=ON");

            digitalWrite(EV_GALO_BAJO_SEC_2_ON, LOW);
            vTaskDelay(pdMS_TO_TICKS(TIME_DELAY_ELEC_VAL));
            digitalWrite(EV_GALO_BAJO_SEC_2_ON, HIGH);

            riego_state.ev_sec2 = true;
        }
        else if (cmd == MQTT_PAYLOAD_OFF_STATE)
        {
            DEBUG_PRINT("Electrovalvula_sec2=OFF");

            digitalWrite(EV_GALO_BAJO_SEC_2_OFF, LOW);
            vTaskDelay(pdMS_TO_TICKS(TIME_DELAY_ELEC_VAL));
            digitalWrite(EV_GALO_BAJO_SEC_2_OFF, HIGH);

            riego_state.ev_sec2 = false;
        }
    }

    // Comprueba si es la electrovalvula del sector 3 de galo bajo y pasa los datos a la funcion
    // que se encarga de activar o desactivar la electrovalvula
    if (device == MQTT_TOPIC_CMD_RIEGO_EV_SEC3)
    {
        // Finaliza la conexion LoRa a fin de evitar las interferencias con las bobinas de las electrovalvulas que se producen en pruebas
        // end_lora();

        // Control riego huerto
        if (cmd == MQTT_PAYLOAD_ON_STATE && riego_state.ev_sec3 == false)
        {
            DEBUG_PRINT("Electrovalvula_sec3=ON");

            digitalWrite(EV_GALO_BAJO_SEC_3_ON, LOW);
            vTaskDelay(pdMS_TO_TICKS(TIME_DELAY_ELEC_VAL));
            digitalWrite(EV_GALO_BAJO_SEC_3_ON, HIGH);

            riego_state.ev_sec3 = true;
        }
        else if (cmd == MQTT_PAYLOAD_OFF_STATE)
        {
            DEBUG_PRINT("Electrovalvula_sec3=OFF");

            digitalWrite(EV_GALO_BAJO_SEC_3_OFF, LOW);
            vTaskDelay(pdMS_TO_TICKS(TIME_DELAY_ELEC_VAL));
            digitalWrite(EV_GALO_BAJO_SEC_3_OFF, HIGH);

            riego_state.ev_sec3 = false;
        }
    }

    // Log de los estados de las electrovalvulas del nodo riego
    write_log("Electrovalvula_casa=" + String(riego_state.ev_casa ? "ON" : "OFF") +
              ", Electrovalvula_sec1=" + String(riego_state.ev_sec1 ? "ON" : "OFF") +
              ", Electrovalvula_sec2=" + String(riego_state.ev_sec2 ? "ON" : "OFF") +
              ", Electrovalvula_sec3=" + String(riego_state.ev_sec3 ? "ON" : "OFF"));
}

#endif //_DEVICE_RIEGO_HANDLER_H_
