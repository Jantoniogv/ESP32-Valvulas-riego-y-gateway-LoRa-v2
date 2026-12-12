/**
 * @file mqtt_handler.h
 * @brief Cliente MQTT con Auto-Discovery para Home Assistant y pasarela a LoRa.
 * @details Conecta con el Broker MQTT de Home Assistant. Envia payloads de configuración
 *          Home Assistant MQTT Auto-Discovery para registrar automáticamente los switches
 *          y sensores en la interfaz. Escucha órdenes de control y emite paquetes binarios
 *          LoRa hacia los nodos terminales.
 */

#ifndef MQTT_HANDLER_H
#define MQTT_HANDLER_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

#include "device.h"
#include "lora_device_requests.h"
#include "mqtt_devices_topics.h"
#include "device_riego_handler.h"
#include "config.h"
#include "log.h"

WiFiClient esp_client;
PubSubClient mqtt_client(esp_client);

// Envía payloads de auto-descubrimiento JSON a Home Assistant
void publish_ha_discovery()
{
    write_log("Enviando MQTT Auto-Discovery a Home Assistant...");

    // Publica en MQTT los payloads de auto-descubrimiento de Home Assistant del nodo pozo
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_POZO_MOTOR, DISCOVERY_POZO_MOTOR, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_POZO_EV_GALO_BAJO, DISCOVERY_POZO_EV_GALO_BAJO, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_POZO_EV_HUERTO, DISCOVERY_POZO_EV_HUERTO, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_POZO_EV_ERA, DISCOVERY_POZO_EV_ERA, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_POZO_FAN, DISCOVERY_POZO_FAN, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_POZO_CORRIENTE, DISCOVERY_POZO_CORRIENTE, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_POZO_RSSI, DISCOVERY_POZO_RSSI, true);

    delay(5);

    // Publica en MQTT los payloads de auto-descubrimiento de Home Assistant del nodo riego
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_RIEGO_EV_SEC1, DISCOVERY_RIEGO_EV_SEC1, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_RIEGO_EV_SEC2, DISCOVERY_RIEGO_EV_SEC2, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_RIEGO_EV_SEC3, DISCOVERY_RIEGO_EV_SEC3, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_RIEGO_EV_CASA, DISCOVERY_RIEGO_EV_CASA, true);

    // Publica en MQTT los payloads de auto-descubrimiento de Home Assistant del nodo abono
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_RIEGO_EV_ABONO, DISCOVERY_RIEGO_EV_ABONO, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_RIEGO_BOMBA_ABONO, DISCOVERY_RIEGO_BOMBA_ABONO, true);

    delay(5);

    // Publica en MQTT los payloads de auto-descubrimiento de Home Assistant del nodo deposito galo bajo
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_DEP_GALO_BAJO, DISCOVERY_DEP_GALO_BAJO, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_DEP_GALO_BAJO_VOLTAGE, DISCOVERY_DEP_GALO_BAJO_VOLTAGE, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_DEP_GALO_BAJO_RSSI, DISCOVERY_DEP_GALO_BAJO_RSSI, true);

    delay(5);

    // Publica en MQTT los payloads de auto-descubrimiento de Home Assistant del nodo deposito huerto
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_DEP_HUERTO, DISCOVERY_DEP_HUERTO, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_DEP_HUERTO_VOLTAGE, DISCOVERY_DEP_HUERTO_VOLTAGE, true);
    mqtt_client.publish(MQTT_TOPIC_DISCOVERY_DEP_HUERTO_RSSI, DISCOVERY_DEP_HUERTO_RSSI, true);

    // Logging de envío de payloads de auto-descubrimiento a Home Assistant
    write_log("MQTT Auto-Discovery enviado a Home Assistant.");
}

// Publica en MQTT los estados actualizados del nodo pozo
void mqtt_publish_pozo_states()
{
    if (!mqtt_client.connected())
        return;

    // Publica en MQTT los estados actualizados del nodo pozo
    mqtt_client.publish(MQTT_TOPIC_STATE_POZO_MOTOR, pozo_state.motor ? "ON" : "OFF");
    mqtt_client.publish(MQTT_TOPIC_STATE_POZO_EV_GALO_BAJO, pozo_state.ev_dep_galo_bajo ? "ON" : "OFF");
    mqtt_client.publish(MQTT_TOPIC_STATE_POZO_EV_HUERTO, pozo_state.ev_dep_huerto ? "ON" : "OFF");
    mqtt_client.publish(MQTT_TOPIC_STATE_POZO_EV_ERA, pozo_state.ev_era ? "ON" : "OFF");
    mqtt_client.publish(MQTT_TOPIC_STATE_POZO_FAN, pozo_state.dev_fan ? "ON" : "OFF");

    mqtt_client.publish(MQTT_TOPIC_SENSOR_POZO_CORRIENTE, String(pozo_state.motor_current).c_str());
    mqtt_client.publish(MQTT_TOPIC_SENSOR_POZO_RSSI, String(pozo_state.rssi).c_str());

    // Logging de los estados del nodo pozo publicados en MQTT
    write_log("Estados del nodo pozo publicados en MQTT: Motor=" + String(pozo_state.motor ? "ON" : "OFF") +
              ", EV_Galo_Bajo=" + String(pozo_state.ev_dep_galo_bajo ? "ON" : "OFF") +
              ", EV_Huerto=" + String(pozo_state.ev_dep_huerto ? "ON" : "OFF") +
              ", EV_Era=" + String(pozo_state.ev_era ? "ON" : "OFF") +
              ", Fan=" + String(pozo_state.dev_fan ? "ON" : "OFF") +
              ", Corriente=" + String(pozo_state.motor_current) +
              ", RSSI=" + String(pozo_state.rssi));
}

// Publica en MQTT los estados actualizados del nodo deposito galo bajo
void mqtt_publish_deposito_galo_bajo_states()
{
    if (!mqtt_client.connected())
        return;

    // Publica en MQTT los niveles actualizados del nodo depósito galo bajo
    mqtt_client.publish(MQTT_TOPIC_SENSOR_DEP_GALO_BAJO, String(deposito_galo_bajo_state.level).c_str());
    mqtt_client.publish(MQTT_TOPIC_SENSOR_VOLTAGE_DEP_GALO_BAJO, String(deposito_galo_bajo_state.battery_mv).c_str());
    mqtt_client.publish(MQTT_TOPIC_SENSOR_RSSI_DEP_GALO_BAJO, String(deposito_galo_bajo_state.rssi).c_str());

    // Logging de los estados del nodo deposito galo bajo publicados en MQTT
    write_log("Estados del nodo deposito galo bajo publicados en MQTT: Nivel=" + String(deposito_galo_bajo_state.level) +
              ", Voltaje=" + String(deposito_galo_bajo_state.battery_mv) +
              ", RSSI=" + String(deposito_galo_bajo_state.rssi));
}

// Publica en MQTT los estados actualizados del nodo deposito huerto
void mqtt_publish_deposito_huerto_states()
{
    if (!mqtt_client.connected())
        return;

    // Publica en MQTT los niveles actualizados del nodo depósito huerto
    mqtt_client.publish(MQTT_TOPIC_SENSOR_DEP_HUERTO, String(deposito_huerto_state.level).c_str());
    mqtt_client.publish(MQTT_TOPIC_SENSOR_VOLTAGE_DEP_HUERTO, String(deposito_huerto_state.battery_mv).c_str());
    mqtt_client.publish(MQTT_TOPIC_SENSOR_RSSI_DEP_HUERTO, String(deposito_huerto_state.rssi).c_str());

    // Logging de los estados del nodo deposito huerto publicados en MQTT
    write_log("Estados del nodo deposito huerto publicados en MQTT: Nivel=" + String(deposito_huerto_state.level) +
              ", Voltaje=" + String(deposito_huerto_state.battery_mv) +
              ", RSSI=" + String(deposito_huerto_state.rssi));
}

// Publica en MQTT los estados actualizados del nodo riego
void mqtt_publish_riego_galo_bajo_states()
{
    if (!mqtt_client.connected())
        return;

    // Publica en MQTT los estados actualizados del nodo riego
    mqtt_client.publish(MQTT_TOPIC_STATE_RIEGO_EV_SEC1, riego_state.ev_sec1 ? "ON" : "OFF");
    mqtt_client.publish(MQTT_TOPIC_STATE_RIEGO_EV_SEC2, riego_state.ev_sec2 ? "ON" : "OFF");
    mqtt_client.publish(MQTT_TOPIC_STATE_RIEGO_EV_SEC3, riego_state.ev_sec3 ? "ON" : "OFF");
    mqtt_client.publish(MQTT_TOPIC_STATE_RIEGO_EV_CASA, riego_state.ev_casa ? "ON" : "OFF");

    // Logging de los estados del nodo riego publicados en MQTT
    write_log("Estados del nodo riego publicados en MQTT: Electrovalvula_sec1=" + String(riego_state.ev_sec1 ? "ON" : "OFF") +
              ", Electrovalvula_sec2=" + String(riego_state.ev_sec2 ? "ON" : "OFF") +
              ", Electrovalvula_sec3=" + String(riego_state.ev_sec3 ? "ON" : "OFF") +
              ", Electrovalvula_casa=" + String(riego_state.ev_casa ? "ON" : "OFF"));
}

// Publica en MQTT los estados actualizados del nodo abono
void mqtt_publish_abono_galo_bajo_states()
{
    if (!mqtt_client.connected())
        return;

    // Publica en MQTT los estados actualizados del nodo abono
    mqtt_client.publish(MQTT_TOPIC_STATE_ABONO_EV_ABONO, abono_state.ev_abono ? "ON" : "OFF");
    mqtt_client.publish(MQTT_TOPIC_STATE_ABONO_BOMBA_ABONO, abono_state.bomba_abono ? "ON" : "OFF");

    // Logging de los estados del nodo abono publicados en MQTT
    write_log("Estados del nodo abono publicados en MQTT: Electrovalvula_abono=" + String(abono_state.ev_abono ? "ON" : "OFF") +
              ", Bomba_abono=" + String(abono_state.bomba_abono ? "ON" : "OFF") +
              ", RSSI=" + String(abono_state.rssi));
}

// Callback invocado cuando Home Assistant envía un comando MQTT al Gateway
void mqtt_callback(char *topic, byte *payload, unsigned int length)
{
    String payload_str = "";
    for (unsigned int i = 0; i < length; i++)
    {
        payload_str += (char)payload[i];
    }

    write_log("MQTT RX -> Topic: " + String(topic) + " | Msg: " + payload_str);

    String topic_str = String(topic);

    // Comprobar si Home Assistant acaba de arrancar
    if (topic_str == MQTT_TOPIC_HA_STATUS)
    {
        // Si Home Assistant está online, enviar un paquete LoRa CMD_GET_STATUS al Nodo Pozo a fin
        // de obtener el estado actual de los actuadores y sensores,
        // ademas de publicar los payloads de auto-descubrimiento MQTT
        if (length == 6 && strncmp(reinterpret_cast<const char *>(payload), "online", 6) == 0)
        {
            // Registrar dispositivos en Home Assistant mediante Auto-Discovery
            publish_ha_discovery();

            // Solicitar estado actual del nodo pozo para sincronizar los estados de actuadores y sensores al conectarse al Broker MQTT
            get_lora_status_node(NODE_POZO);

            // Solicitar estado actual del nodo abono para sincronizar los estados de actuadores y sensores al conectarse al Broker MQTT
            get_lora_status_node(NODE_ABONO);

            // Publicar los estados actuales del nodo riego en el Broker MQTT
            mqtt_publish_riego_galo_bajo_states();
        }
        return;
    }
    else if (topic_str.startsWith(MQTT_TOPIC_CMD_POZO_CHECK))
    {
        // Verificar si el topico MQTT recibido corresponde a un comando de control de actuadores del nodo pozo
        uint8_t target_bit = 0xFF;
        bool state_on = (payload_str == MQTT_PAYLOAD_ON_STATE);

        if (topic_str == MQTT_TOPIC_CMD_POZO_MOTOR)
            target_bit = 0;
        if (topic_str == MQTT_TOPIC_CMD_POZO_EV_GALO_BAJO)
            target_bit = 1;
        if (topic_str == MQTT_TOPIC_CMD_POZO_EV_HUERTO)
            target_bit = 2;
        if (topic_str == MQTT_TOPIC_CMD_POZO_EV_ERA)
            target_bit = 3;
        if (topic_str == MQTT_TOPIC_CMD_POZO_FAN)
            target_bit = 4;

        if (target_bit != 0xFF)
        {
            // Construir payload LoRa CMD_SET_OUTPUTS dirigido al nodo pozo
            uint8_t device_mask = (1 << target_bit);
            uint8_t state_mask = state_on ? (1 << target_bit) : 0;

            set_lora_commands_node(NODE_POZO, device_mask, state_mask);
        }
    }
    else if (topic_str.startsWith(MQTT_TOPIC_CMD_RIEGO_CHECK))
    {
        // Verificar si el topico MQTT recibido corresponde a un comando de control de actuadores del nodo riego
        uint8_t target_bit = 0xFF;

        if (topic_str == MQTT_TOPIC_CMD_RIEGO_EV_SEC1)
            target_bit = 0;
        if (topic_str == MQTT_TOPIC_CMD_RIEGO_EV_SEC2)
            target_bit = 1;
        if (topic_str == MQTT_TOPIC_CMD_RIEGO_EV_SEC3)
            target_bit = 2;
        if (topic_str == MQTT_TOPIC_CMD_RIEGO_EV_CASA)
            target_bit = 3;

        // Llamada a la función que maneja los comandos de riego
        device_riego_handler(topic_str, payload_str);

        // Publicar los estados actuales del nodo riego en el Broker MQTT después de procesar el comando
        mqtt_publish_riego_galo_bajo_states();
    }
    else if (topic_str.startsWith(MQTT_TOPIC_CMD_ABONO_CHECK))
    {
        // Verificar si el topico MQTT recibido corresponde a un comando de control de actuadores del nodo abono
        uint8_t target_bit = 0xFF;
        bool state_on = (payload_str == MQTT_PAYLOAD_ON_STATE);

        if (topic_str == MQTT_TOPIC_CMD_ABONO_EV_ABONO)
            target_bit = 1;
        if (topic_str == MQTT_TOPIC_CMD_ABONO_BOMBA_ABONO)
            target_bit = 2;

        if (target_bit != 0xFF)
        {
            // Construir payload LoRa CMD_SET_OUTPUTS dirigido al nodo abono
            uint8_t device_mask = (1 << target_bit);
            uint8_t state_mask = state_on ? (1 << target_bit) : 0;

            set_lora_commands_node(NODE_ABONO, device_mask, state_mask);
        }
    }
}

// Reconexión periódica al Broker MQTT
void mqtt_reconnect()
{
    static uint32_t last_reconnect_attempt = 0;

    Config configData;

    if (!mqtt_client.connected() && (millis() - last_reconnect_attempt > 5000))
    {
        last_reconnect_attempt = millis();
        write_log("Intentando conexión con Broker MQTT Home Assistant...");

        if (mqtt_client.connect("ESP32_Riego_Gateway", configData.getMqttUser(), configData.getMqttPass()))
        {
            write_log("Conectado con éxito al Broker MQTT.");

            // Suscribirse a los tópicos de control del nodo pozo
            mqtt_client.subscribe(MQTT_TOPIC_CMD_POZO_SUSCRIBE);

            // Suscribirse a los tópicos de control del nodo riego
            mqtt_client.subscribe(MQTT_TOPIC_CMD_RIEGO_SUSCRIBE);

            // Suscripción al estado de Home Assistant
            mqtt_client.subscribe(MQTT_TOPIC_HA_STATUS);

            // Registrar dispositivos en Home Assistant mediante Auto-Discovery
            publish_ha_discovery();

            // Solicitar estado actual del nodo pozo para sincronizar los estados de actuadores y sensores al conectarse al Broker MQTT
            get_lora_status_node(NODE_POZO);
        }
        else
        {
            write_log("Fallo de conexión MQTT. rc=" + String(mqtt_client.state()));
        }
    }
}

// Procesa el ciclo MQTT en cada iteración
void mqtt_loop()
{
    if (!mqtt_client.connected())
    {
        mqtt_reconnect();
    }
    mqtt_client.loop();
}

#endif // MQTT_HANDLER_H