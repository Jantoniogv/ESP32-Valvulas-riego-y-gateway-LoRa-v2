/**
 * @file main.cpp
 * @brief Punto de entrada principal del Gateway (Estación Base Riego).
 * @details Inicializa secuencialmente la radio LoRa (RadioLib), la conexión WiFi y MQTT
 *          hacia Home Assistant, y activa el servidor web con OTA. El bucle principal loop()
 *          gestiona la comprobación de radio no bloqueante y el cliente MQTT.
 */

#include <Arduino.h>

#include "config.h"
#include "wifi_functions.h"
#include "server_functions.h"
#include "lora_init.h"
#include "lora_receiver.h"
#include "mqtt_handler.h"
#include "device.h"

// Instanciación de variables de estado global
pozo_state_t pozo_state;
riego_state_t riego_state;
abono_state_t abono_state;
deposito_state_t deposito_galo_bajo_state;
deposito_state_t deposito_huerto_state;

void setup()
{
  Serial.begin(115200);

  // Borra todas las claves del espacio de nombres en memoria
  // eraseFlash("config");

  // 1. Inicialización de la radio LoRa SX1278 (RadioLib)
  init_lora();

  // 2. Conectar red WiFi local y arrancar el servidor HTTP + OTA
  Config config_data;
  WiFi.onEvent(WiFiEvent);
  WiFi.mode(config_data.getWifiType());
  wifiConnectAP();
  wifiConnectSTA();
  init_server();

  // 3. Configurar servidor Broker MQTT
  mqtt_client.setBufferSize(1024);
  mqtt_client.setServer(config_data.getMqttServer(), config_data.getMqttPort());
  mqtt_client.setCallback(mqtt_callback);

  // 4. Publicar en el log de eventos y en la consola que el sistema está listo y operativo
  write_log("ESP32 - Valvulas riego y gateway LoRa v2 listo y operativo.");
  DEBUG_PRINT("ESP32 - Valvulas riego y gateway LoRa v2 listo y operativo.");
}

void loop()
{
  // 1. Procesar loop de comunicaciones MQTT con Home Assistant
  mqtt_loop();

  // 2. Inspección de paquetes LoRa entrantes con validación CRC-16
  check_lora_data();

  // 3. Llamar a loop() para gestionar el reinicio automático tras actualizar
  ElegantOTA.loop();

  // 4. Ceder CPU brevemente para alimentar el watchdog del ESP32
  delay(1);
}