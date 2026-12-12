/**
 * @file mqtt_devices_topics.h
 * @brief Topics de MQTT para los dispositivos de la red.
 * @details Define los topics de MQTT utilizados para la interacción con Home Assistant y otros dispositivos de la red, ademas de
 * los payloads de auto-descubrimiento.
 */

#ifndef MQTT_DEVICES_TOPICS_H
#define MQTT_DEVICES_TOPICS_H

#include <Arduino.h>

// Payloads de estado MQTT para actuadores ON/OFF
#define MQTT_PAYLOAD_ON_STATE "ON"
#define MQTT_PAYLOAD_OFF_STATE "OFF"

// Tópicos MQTT para comandos entrantes desde Home Assistant para los actuadores del nodo pozo
#define MQTT_TOPIC_CMD_POZO_MOTOR "galo_bajo/pozo/cmd/motor"
#define MQTT_TOPIC_CMD_POZO_EV_GALO_BAJO "galo_bajo/pozo/cmd/ev_galo_bajo"
#define MQTT_TOPIC_CMD_POZO_EV_HUERTO "galo_bajo/pozo/cmd/ev_huerto"
#define MQTT_TOPIC_CMD_POZO_EV_ERA "galo_bajo/pozo/cmd/ev_era"
#define MQTT_TOPIC_CMD_POZO_FAN "galo_bajo/pozo/cmd/fan"

// Tópicos MQTT para comandos entrantes desde Home Assistant para los actuadores del nodo riego
#define MQTT_TOPIC_CMD_RIEGO_EV_SEC1 "galo_bajo/riego/cmd/ev_sec1"
#define MQTT_TOPIC_CMD_RIEGO_EV_SEC2 "galo_bajo/riego/cmd/ev_sec2"
#define MQTT_TOPIC_CMD_RIEGO_EV_SEC3 "galo_bajo/riego/cmd/ev_sec3"
#define MQTT_TOPIC_CMD_RIEGO_EV_CASA "galo_bajo/riego/cmd/ev_casa"

// Tópicos MQTT para comandos entrantes desde Home Assistant para los actuadores del nodo abono
#define MQTT_TOPIC_CMD_ABONO_EV_ABONO "galo_bajo/abono/cmd/ev_abono"
#define MQTT_TOPIC_CMD_ABONO_BOMBA_ABONO "galo_bajo/abono/cmd/bomba_abono"

// Tópicos MQTT para estado publicado hacia Home Assistant desde el nodo pozo
#define MQTT_TOPIC_STATE_POZO_MOTOR "galo_bajo/pozo/state/motor"
#define MQTT_TOPIC_STATE_POZO_EV_GALO_BAJO "galo_bajo/pozo/state/ev_galo_bajo"
#define MQTT_TOPIC_STATE_POZO_EV_HUERTO "galo_bajo/pozo/state/ev_huerto"
#define MQTT_TOPIC_STATE_POZO_EV_ERA "galo_bajo/pozo/state/ev_era"
#define MQTT_TOPIC_STATE_POZO_FAN "galo_bajo/pozo/state/fan"
#define MQTT_TOPIC_SENSOR_POZO_CORRIENTE "galo_bajo/pozo/sensor/amperios_motor"
#define MQTT_TOPIC_SENSOR_POZO_RSSI "galo_bajo/pozo/sensor/rssi"

// Tópicos MQTT para estado publicado hacia Home Assistant desde el nodo riego
#define MQTT_TOPIC_STATE_RIEGO_EV_SEC1 "galo_bajo/riego/state/ev_sec1"
#define MQTT_TOPIC_STATE_RIEGO_EV_SEC2 "galo_bajo/riego/state/ev_sec2"
#define MQTT_TOPIC_STATE_RIEGO_EV_SEC3 "galo_bajo/riego/state/ev_sec3"
#define MQTT_TOPIC_STATE_RIEGO_EV_CASA "galo_bajo/riego/state/ev_casa"

// Tópicos MQTT para estado publicado hacia Home Assistant desde el nodo abono
#define MQTT_TOPIC_STATE_ABONO_EV_ABONO "galo_bajo/abono/state/ev_abono"
#define MQTT_TOPIC_STATE_ABONO_BOMBA_ABONO "galo_bajo/abono/state/bomba_abono"
#define MQTT_TOPIC_SENSOR_ABONO_RSSI "galo_bajo/abono/sensor/rssi"

// Tópicos MQTT para telemetría del nodo depósito galo bajo
#define MQTT_TOPIC_SENSOR_DEP_GALO_BAJO "galo_bajo/deposito/galo_bajo/sensor/nivel"
#define MQTT_TOPIC_SENSOR_VOLTAGE_DEP_GALO_BAJO "galo_bajo/deposito/galo_bajo/sensor/voltaje"
#define MQTT_TOPIC_SENSOR_RSSI_DEP_GALO_BAJO "galo_bajo/deposito/galo_bajo/sensor/rssi"

// Tópicos MQTT para telemetría del nodo depósito huerto
#define MQTT_TOPIC_SENSOR_DEP_HUERTO "galo_bajo/deposito/huerto/sensor/nivel"
#define MQTT_TOPIC_SENSOR_VOLTAGE_DEP_HUERTO "galo_bajo/deposito/huerto/sensor/voltaje"
#define MQTT_TOPIC_SENSOR_RSSI_DEP_HUERTO "galo_bajo/deposito/huerto/sensor/rssi"

// Tópico MQTT para suscripción a todos los comandos hacia el nodo pozo desde Home Assistant
#define MQTT_TOPIC_CMD_POZO_SUSCRIBE "galo_bajo/pozo/cmd/#"

// Tópico MQTT para suscripción a todos los comandos hacia el nodo riego desde Home Assistant
#define MQTT_TOPIC_CMD_RIEGO_SUSCRIBE "galo_bajo/riego/cmd/#"

// Tópico MQTT para suscripción a todos los comandos hacia el nodo abono desde Home Assistant
#define MQTT_TOPIC_CMD_ABONO_SUSCRIBE "galo_bajo/abono/cmd/#"

// Cadena comprobacion de los comandos entrantes desde Home Assistant para el nodo pozo
#define MQTT_TOPIC_CMD_POZO_CHECK "galo_bajo/pozo/cmd"

// Cadena comprobacion de los comandos entrantes desde Home Assistant para el nodo riego
#define MQTT_TOPIC_CMD_RIEGO_CHECK "galo_bajo/riego/cmd"

// Cadena comprobacion de los comandos entrantes desde Home Assistant para el nodo abono
#define MQTT_TOPIC_CMD_ABONO_CHECK "galo_bajo/abono/cmd"

// Tópico MQTT para el estado de Home Assistant
#define MQTT_TOPIC_HA_STATUS "homeassistant/status"

// Tópicos MQTT para auto-descubrimiento de Home Assistant de los actuadores y sensores del nodo pozo
#define MQTT_TOPIC_DISCOVERY_POZO_MOTOR "homeassistant/switch/galo_bajo_pozo/motor/config"
#define MQTT_TOPIC_DISCOVERY_POZO_EV_GALO_BAJO "homeassistant/switch/galo_bajo_pozo/ev_galo_bajo/config"
#define MQTT_TOPIC_DISCOVERY_POZO_EV_HUERTO "homeassistant/switch/galo_bajo_pozo/ev_huerto/config"
#define MQTT_TOPIC_DISCOVERY_POZO_EV_ERA "homeassistant/switch/galo_bajo_pozo/ev_era/config"
#define MQTT_TOPIC_DISCOVERY_POZO_FAN "homeassistant/switch/galo_bajo_pozo/fan/config"
#define MQTT_TOPIC_DISCOVERY_POZO_CORRIENTE "homeassistant/sensor/galo_bajo_pozo/corriente/config"
#define MQTT_TOPIC_DISCOVERY_POZO_RSSI "homeassistant/sensor/galo_bajo_pozo/rssi/config"

// Tópicos MQTT para auto-descubrimiento de Home Assistant de los actuadores y sensores del nodo riego
#define MQTT_TOPIC_DISCOVERY_RIEGO_EV_SEC1 "homeassistant/switch/galo_bajo_riego/ev_sec1/config"
#define MQTT_TOPIC_DISCOVERY_RIEGO_EV_SEC2 "homeassistant/switch/galo_bajo_riego/ev_sec2/config"
#define MQTT_TOPIC_DISCOVERY_RIEGO_EV_SEC3 "homeassistant/switch/galo_bajo_riego/ev_sec3/config"
#define MQTT_TOPIC_DISCOVERY_RIEGO_EV_CASA "homeassistant/switch/galo_bajo_riego/ev_casa/config"

// Topicos MQTT para auto-descubrimiento de Home Assistant de los actuadores y sensores del nodo abono
#define MQTT_TOPIC_DISCOVERY_RIEGO_EV_ABONO "homeassistant/switch/galo_bajo_abono/ev_abono/config"
#define MQTT_TOPIC_DISCOVERY_RIEGO_BOMBA_ABONO "homeassistant/switch/galo_bajo_abono/bomba_abono/config"

// Tópicos MQTT para auto-descubrimiento de Home Assistant de los sensores del nodo depósito galo bajo
#define MQTT_TOPIC_DISCOVERY_DEP_GALO_BAJO "homeassistant/sensor/galo_bajo_deposito/galo_bajo/config"
#define MQTT_TOPIC_DISCOVERY_DEP_GALO_BAJO_VOLTAGE "homeassistant/sensor/galo_bajo_deposito/galo_bajo/voltaje/config"
#define MQTT_TOPIC_DISCOVERY_DEP_GALO_BAJO_RSSI "homeassistant/sensor/galo_bajo_deposito/galo_bajo/rssi/config"

// Tópicos MQTT para auto-descubrimiento de Home Assistant de los sensores del nodo depósito huerto
#define MQTT_TOPIC_DISCOVERY_DEP_HUERTO "homeassistant/sensor/galo_bajo_deposito/huerto/config"
#define MQTT_TOPIC_DISCOVERY_DEP_HUERTO_VOLTAGE "homeassistant/sensor/galo_bajo_deposito/huerto/voltaje/config"
#define MQTT_TOPIC_DISCOVERY_DEP_HUERTO_RSSI "homeassistant/sensor/galo_bajo_deposito/huerto/rssi/config"

// ***** Payloads de auto-descubrimiento JSON para Home Assistant ***** //

// Bloque payload padre de dispositivo compartido (se concatena en tiempo de compilación)
#define HA_DEVICE_JSON                                      \
  ", \"dev\": {"                                            \
  "\"ids\": [\"esp32_valvulas_riego_y_gateway_lora_v2\"],"  \
  "\"name\": \"ESP32 - Valvulas riego y gateway LoRa v2\"," \
  "\"mf\": \"eolivo\","                                     \
  "\"mdl\": \"ESP32 - Valvulas riego y gateway LoRa v2\","  \
  "\"sw\": \"1.0.0\""                                       \
  "}"                                                       \
  "}"

// ----- Nodo Pozo - Actuadores y sensores

// 1. Switch Motor Pozo
constexpr const char *DISCOVERY_POZO_MOTOR = R"({
  "name": "Motor pozo galo bajo",
  "uniq_id": "motor_pozo_galo_bajo",
  "cmd_t": ")" MQTT_TOPIC_CMD_POZO_MOTOR R"(",
  "stat_t": ")" MQTT_TOPIC_STATE_POZO_MOTOR R"(",
  "pl_on": "ON",
  "pl_off": "OFF")" HA_DEVICE_JSON;

// 2. Switch electroválvula depósito galo bajo
constexpr const char *DISCOVERY_POZO_EV_GALO_BAJO = R"({
  "name": "EV deposito galo bajo",
  "uniq_id": "pozo_ev_galo_bajo",
  "cmd_t": ")" MQTT_TOPIC_CMD_POZO_EV_GALO_BAJO R"(",
  "stat_t": ")" MQTT_TOPIC_STATE_POZO_EV_GALO_BAJO R"(",
  "pl_on": "ON",
  "pl_off": "OFF")" HA_DEVICE_JSON;

// 3. Switch electroválvula depósito huerto
constexpr const char *DISCOVERY_POZO_EV_HUERTO = R"({
  "name": "EV deposito huerto",
  "uniq_id": "pozo_ev_huerto",
  "cmd_t": ")" MQTT_TOPIC_CMD_POZO_EV_HUERTO R"(",
  "stat_t": ")" MQTT_TOPIC_STATE_POZO_EV_HUERTO R"(",
  "pl_on": "ON",
  "pl_off": "OFF")" HA_DEVICE_JSON;

// 4. Switch electroválvula era
constexpr const char *DISCOVERY_POZO_EV_ERA = R"({
  "name": "EV era",
  "uniq_id": "pozo_ev_era",
  "cmd_t": ")" MQTT_TOPIC_CMD_POZO_EV_ERA R"(",
  "stat_t": ")" MQTT_TOPIC_STATE_POZO_EV_ERA R"(",
  "pl_on": "ON",
  "pl_off": "OFF")" HA_DEVICE_JSON;

// 5. Switch ventilador cuadro
constexpr const char *DISCOVERY_POZO_FAN = R"({
  "name": "Ventilador cuadro pozo",
  "uniq_id": "pozo_fan",
  "cmd_t": ")" MQTT_TOPIC_CMD_POZO_FAN R"(",
  "stat_t": ")" MQTT_TOPIC_STATE_POZO_FAN R"(",
  "pl_on": "ON",
  "pl_off": "OFF")" HA_DEVICE_JSON;

// 6. Sensor corriente motor (A)
constexpr const char *DISCOVERY_POZO_CORRIENTE = R"({
  "name": "Corriente motor pozo",
  "uniq_id": "pozo_corriente",
  "stat_t": ")" MQTT_TOPIC_SENSOR_POZO_CORRIENTE R"(",
  "unit_of_meas": "A",
  "dev_cla": "current")" HA_DEVICE_JSON;

// 7. Sensor rssi nodo pozo (dBm)
constexpr const char *DISCOVERY_POZO_RSSI = R"({
  "name": "RSSI nodo pozo",
  "uniq_id": "pozo_rssi",
  "stat_t": ")" MQTT_TOPIC_SENSOR_POZO_RSSI R"(",
  "unit_of_meas": "dBm",
  "dev_cla": "signal_strength")" HA_DEVICE_JSON;

// ----- Nodo riego - Actuadores

// 1. Switch ev sec1
constexpr const char *DISCOVERY_RIEGO_EV_SEC1 = R"({
  "name": "EV sec1",
  "uniq_id": "riego_ev_sec1",
  "cmd_t": ")" MQTT_TOPIC_CMD_RIEGO_EV_SEC1 R"(",
  "stat_t": ")" MQTT_TOPIC_STATE_RIEGO_EV_SEC1 R"(",
  "pl_on": "ON",
  "pl_off": "OFF")" HA_DEVICE_JSON;

// 2. Switch ev sec2
constexpr const char *DISCOVERY_RIEGO_EV_SEC2 = R"({
  "name": "EV sec2",
  "uniq_id": "riego_ev_sec2",
  "cmd_t": ")" MQTT_TOPIC_CMD_RIEGO_EV_SEC2 R"(",
  "stat_t": ")" MQTT_TOPIC_STATE_RIEGO_EV_SEC2 R"(",
  "pl_on": "ON",
  "pl_off": "OFF")" HA_DEVICE_JSON;

// 3. Switch ev sec3
constexpr const char *DISCOVERY_RIEGO_EV_SEC3 = R"({  
  "name": "EV sec3",
  "uniq_id": "riego_ev_sec3",
  "cmd_t": ")" MQTT_TOPIC_CMD_RIEGO_EV_SEC3 R"(",
  "stat_t": ")" MQTT_TOPIC_STATE_RIEGO_EV_SEC3 R"(",
  "pl_on": "ON",
  "pl_off": "OFF")" HA_DEVICE_JSON;

// 4. Switch ev casa
constexpr const char *DISCOVERY_RIEGO_EV_CASA = R"({  
  "name": "EV casa",
  "uniq_id": "riego_ev_casa",
  "cmd_t": ")" MQTT_TOPIC_CMD_RIEGO_EV_CASA R"(",
  "stat_t": ")" MQTT_TOPIC_STATE_RIEGO_EV_CASA R"(",
  "pl_on": "ON",
  "pl_off": "OFF")" HA_DEVICE_JSON;

// 5. Switch ev abono
constexpr const char *DISCOVERY_RIEGO_EV_ABONO = R"({ 
  "name": "EV abono",
  "uniq_id": "riego_ev_abono",
  "cmd_t": ")" MQTT_TOPIC_CMD_ABONO_EV_ABONO R"(",
  "stat_t": ")" MQTT_TOPIC_STATE_ABONO_EV_ABONO R"(",
  "pl_on": "ON",
  "pl_off": "OFF")" HA_DEVICE_JSON;

// 6. Switch bomba abono
constexpr const char *DISCOVERY_RIEGO_BOMBA_ABONO = R"({    
  "name": "Bomba abono",
  "uniq_id": "riego_bomba_abono",
  "cmd_t": ")" MQTT_TOPIC_CMD_ABONO_BOMBA_ABONO R"(",
  "stat_t": ")" MQTT_TOPIC_STATE_ABONO_BOMBA_ABONO R"(",
  "pl_on": "ON",
  "pl_off": "OFF")" HA_DEVICE_JSON;

// ----- Nodo Depósito Galo Bajo - Sensores

// 1. Sensor nivel depósito galo bajo (%)
constexpr const char *DISCOVERY_DEP_GALO_BAJO = R"({
  "name": "Nivel deposito galo bajo",
  "uniq_id": "dep_nivel_galo_bajo",
  "stat_t": ")" MQTT_TOPIC_SENSOR_DEP_GALO_BAJO R"(",
  "unit_of_meas": "%",
  "icon": "mdi:water-percent")" HA_DEVICE_JSON;

// 2. Sensor voltaje batería depósito galo bajo (mV)
constexpr const char *DISCOVERY_DEP_GALO_BAJO_VOLTAGE = R"({
  "name": "Voltaje batería depósito galo bajo",
  "uniq_id": "dep_bateria_galo_bajo",
  "stat_t": ")" MQTT_TOPIC_SENSOR_VOLTAGE_DEP_GALO_BAJO R"(",
  "unit_of_meas": "V",
  "dev_cla": "voltage")" HA_DEVICE_JSON;

// 3. Sensor RSSI Nodo Depósito Galo Bajo (dBm)
constexpr const char *DISCOVERY_DEP_GALO_BAJO_RSSI = R"({
  "name": "RSSI nodo depósito galo bajo",
  "uniq_id": "dep_rssi_galo_bajo",
  "stat_t": ")" MQTT_TOPIC_SENSOR_RSSI_DEP_GALO_BAJO R"(",
  "unit_of_meas": "dBm",
  "dev_cla": "signal_strength")" HA_DEVICE_JSON;

// ----- Nodo Depósito Huerto - Sensores

// 1. Sensor Nivel Depósito Huerto (%)
constexpr const char *DISCOVERY_DEP_HUERTO = R"({
  "name": "Nivel deposito huerto",
  "uniq_id": "dep_nivel_huerto",
  "stat_t": ")" MQTT_TOPIC_SENSOR_DEP_HUERTO R"(",
  "unit_of_meas": "%",
  "icon": "mdi:water-percent")" HA_DEVICE_JSON;

// 2. Sensor voltaje batería depósito huerto (mV)
constexpr const char *DISCOVERY_DEP_HUERTO_VOLTAGE = R"({
  "name": "Voltaje batería depósito huerto",
  "uniq_id": "dep_bateria_huerto",
  "stat_t": ")" MQTT_TOPIC_SENSOR_VOLTAGE_DEP_HUERTO R"(",
  "unit_of_meas": "V",
  "dev_cla": "voltage")" HA_DEVICE_JSON;

// 3. Sensor RSSI Nodo Depósito Huerto (dBm)
constexpr const char *DISCOVERY_DEP_HUERTO_RSSI = R"({  
  "name": "RSSI nodo depósito huerto",
  "uniq_id": "dep_rssi_huerto",
  "stat_t": ")" MQTT_TOPIC_SENSOR_RSSI_DEP_HUERTO R"(",
  "unit_of_meas": "dBm",
  "dev_cla": "signal_strength")" HA_DEVICE_JSON;

#endif // MQTT_DEVICES_TOPICS_H