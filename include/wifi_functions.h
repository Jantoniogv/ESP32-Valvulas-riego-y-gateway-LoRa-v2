#ifndef _WIFI_FUNCTIONS_H
#define _WIFI_FUNCTIONS_H
#include <Arduino.h>
#include <WiFi.h>

#include "config.h"
#include "log.h"
#include "debug_utils.h"

// Función para configurar la conexión WiFi en modo STA con IP estática
void wifiConfigSTA(IPAddress local_ip, IPAddress gateway, IPAddress subnet, IPAddress dns1 = (uint32_t)0x00000000, IPAddress dns2 = (uint32_t)0x00000000)
{

    WiFi.config(local_ip, gateway, subnet, dns1, dns2);
    WiFi.reconnect();
}

// Función para cambiar la IP del modo  AP (Access Point) del ESP32
bool wifiConfigAP(IPAddress ip, IPAddress subnet = IPAddress(255, 255, 255, 0))
{
    bool status = WiFi.softAPConfig(ip, ip, subnet);

    return status;
}

void wifiConnectAP()
{
    Config configData;

    WiFi.softAP(configData.getSsidAP(), configData.getPassAP());

    // Configurar la IP del modo AP
    wifiConfigAP(configData.getIPap());

    // Log de depuración para indicar que el modo AP está activo y la IP asignada
    write_log("Conexion modo AP activa \nIP del modo AP: " + WiFi.softAPIP().toString());
    DEBUG_PRINT("Conexion modo AP activa \nIP del modo AP: " + WiFi.softAPIP().toString() +
                "\nSSID AP: " + static_cast<String>(configData.getSsidAP()) +
                "\nPass AP: " + static_cast<String>(configData.getPassAP()));
}

bool wifiConnectSTA() // wifi_mode_t mode, const char *ssidSTA, const char *passSTA
{
    Config configData;

    if (configData.getWifiType() != WIFI_MODE_AP)
    {
        WiFi.begin(configData.getSsidSTA(), configData.getPassSTA());

        if (WiFi.status() != WL_CONNECTED)
        {

            DEBUG_PRINT("Connecting");

            int n = 0;
            while (WiFi.status() != WL_CONNECTED && n < 20)
            {
                vTaskDelay(pdMS_TO_TICKS(1000));
                DEBUG_PRINT(".");
                n++;
            }
        }

        if (WiFi.status() == WL_CONNECTED)
        {

            // Configurar la IP del modo cliente en caso de configurar una IP fija
            if (configData.getIPsta() != initIPsta)
            {
                wifiConfigSTA(configData.getIPsta(), configData.getGateway(), configData.getSubnet());
            }

            // Log de depuración para indicar que el modo STA está activo y la IP asignada
            write_log("Conexion modo STA activa \nIP del modo STA: " + WiFi.localIP().toString() +
                      "\nSSID STA: " + static_cast<String>(configData.getSsidSTA()));
            DEBUG_PRINT("Conexion modo STA activa \nIP del modo STA: " + WiFi.localIP().toString() +
                        "\nSSID STA: " + static_cast<String>(configData.getSsidSTA()));

            return true;
        }
    }
    return false;
}

void WiFiEvent(WiFiEvent_t event)
{
    // Log de depuración para indicar que se ha recibido un evento de WiFi
    write_log("Evento de WiFi recibido: " + String(event));
    DEBUG_PRINT("Evento de WiFi recibido: " + String(event));

    switch (event)
    {
    case ARDUINO_EVENT_WIFI_STA_DISCONNECTED:

        // Log de depuración para indicar que la conexión WiFi se ha perdido y se está intentando reconectar
        write_log("Conexion WiFi perdida, intentando reconectar...");
        DEBUG_PRINT("Conexion WiFi perdida, intentando reconectar...");

        WiFi.reconnect();
        break;

    default:
        break;
    }
}

#endif //_WIFI_FUNCTIONS_H