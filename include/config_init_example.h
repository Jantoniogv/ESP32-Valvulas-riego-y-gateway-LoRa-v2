#ifndef _CONFIGINIT_H_
#define _CONFIGINIT_H_
#include <Arduino.h>

#include <wifi.h>

wifi_mode_t initWifiType = WIFI_MODE_APSTA;

String initSsidAP = "ESP32_Valvulas_Gateway_v2";
String initPassAP = "admin_admin";

String initSsidSTA = "Your_SSID";
String initPassSTA = "Your_Password";

String initHost = "ESP32_Valvulas_Gateway_v2";

IPAddress initIPap(192, 168, 10, 1);

IPAddress initIPsta(0, 0, 0, 0);
IPAddress initGateway(0, 0, 0, 0);
IPAddress initSubnet(255, 255, 255, 0);

IPAddress init_mqtt_server(192, 168, 0, 0); // Reemplazar con la dirección IP de tu servidor MQTT
uint16_t init_mqtt_port = 1883;
String init_mqtt_user = "username"; // Reemplazar con el nombre de usuario de tu servidor MQTT
String init_mqtt_pass = "password"; // Reemplazar con la contraseña de tu servidor MQTT

#endif //_CONFIGINIT_H_