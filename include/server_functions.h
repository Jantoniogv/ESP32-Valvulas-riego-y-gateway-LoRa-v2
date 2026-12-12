/**
 * @file server_functions.h
 * @brief Servidor HTTP asíncrono y módulo de actualización de firmware OTA.
 * @details Utiliza el procesador de plantillas html_template_processor() para renderizar
 *          las variables directamente desde Flash (PROGMEM) y gestionar la consola de logs
 *          así como las actualizaciones de firmware asíncronas vía AsyncElegantOTA (/update).
 */

#ifndef SERVER_FUNCTIONS_H
#define SERVER_FUNCTIONS_H

#include <ESPAsyncWebServer.h>
#include <ElegantOTA.h>
#include "save_flash.h"
#include "config.h"
#include "page_config.h"
#include "log.h"

AsyncWebServer server(80);

// Sustitución de variables de la plantilla HTML servida directamente desde Flash
String html_template_processor(const String &var)
{
  Config config_data;
  if (var == "SSID_AP")
    return config_data.getSsidAP();
  if (var == "PASS_AP")
    return config_data.getPassAP();
  if (var == "IP_AP")
    return config_data.getIPap().toString();
  if (var == "CHECK_WIFI")
    return (config_data.getWifiType() == WIFI_MODE_APSTA) ? "checked" : "";
  if (var == "SSID_STA")
    return config_data.getSsidSTA();
  if (var == "PASS_STA")
    return config_data.getPassSTA();
  if (var == "IP_STA")
    return config_data.getIPsta().toString();
  if (var == "MQTT_SERVER")
    return config_data.getMqttServer().toString();
  if (var == "MQTT_PORT")
    return String(config_data.getMqttPort());
  if (var == "MQTT_USER")
    return config_data.getMqttUser();
  if (var == "MQTT_PASS")
    return config_data.getMqttPass();
  return String();
}

void init_server()
{
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
            { request->send(200, "text/html", config_page_html, html_template_processor); });

  server.on("/ESPControl.css", HTTP_GET, [](AsyncWebServerRequest *request)
            { request->send(200, "text/css", config_page_css); });

  server.on("/log", HTTP_GET, [](AsyncWebServerRequest *request)
            { request->send(200, "text/plain", read_log()); });

  server.on("/change_conf", HTTP_POST, [](AsyncWebServerRequest *request)
            {
              Config configData;

              // Lista de parámetros recibidos en la solicitud POST
              int params = request->params();

    for (int i = 0; i < params; i++)
    {
      const AsyncWebParameter *p = request->getParam(i);
      if (p->isPost())
      {
        Serial.printf("POST[%s]: %s\n", p->name().c_str(), p->value().c_str());
      }
    }

   // Check POST ssidAP
    if (request->hasParam("ssidAP", true))
    {
      const AsyncWebParameter *p = request->getParam("ssidAP", true);
      if(p->value() != ""){
      configData.setSsidAP( p->value());
      }

      Serial.printf("POSTValue[%s]: %s\n", p->name().c_str(), p->value().c_str());
    }

    // Check POST passAP
    if (request->hasParam("passAP", true))
    {
      const AsyncWebParameter *p = request->getParam("passAP", true);
      if(p->value() != ""){
      configData.setPassAP( p->value());
      }

      Serial.printf("POSTValue[%s]: %s\n", p->name().c_str(), p->value().c_str());
    }

 // Check POST IPap
    if (request->hasParam("IPap", true))
    {
      const AsyncWebParameter *p = request->getParam("IPap", true);
      if(p->value() != ""){
      configData.setIPap( p->value());
      }

      Serial.printf("POSTValue[%s]: %s\n", p->name().c_str(), p->value().c_str());
    }

    // Check POST activate_wifi
    if (request->hasParam("activate_wifi", true))
    {
      const AsyncWebParameter *p = request->getParam("activate_wifi", true);
      if(p->value() == "on"){
      configData.setWifiType(WIFI_MODE_APSTA);
      }
      Serial.printf("POSTValue[%s]: %s\n", p->name().c_str(), p->value().c_str());
      }
      else{
        configData.setWifiType(WIFI_MODE_AP);
        Serial.println("WifiSTA=off");
      }

    // Check POST ssidSTA
    if (request->hasParam("ssidSTA", true))
    {
      const AsyncWebParameter *p = request->getParam("ssidSTA", true);
      if(p->value() != ""){
      configData.setSsidSTA( p->value());
      }

      Serial.printf("POSTValue[%s]: %s\n", p->name().c_str(), p->value().c_str());
    }
    else{
        configData.setSsidSTA("");
        Serial.println("ssidSTA=off");
      }

    // Check POST passSTA
    if (request->hasParam("passSTA", true))
    {
      const AsyncWebParameter *p = request->getParam("passSTA", true);
      if(p->value() != ""){
      configData.setPassSTA( p->value());
      }

      Serial.printf("POSTValue[%s]: %s\n", p->name().c_str(), p->value().c_str());
    }
    else{
        configData.setPassSTA("");
        Serial.println("passSTA=off");
      }

    // Check POST IPsta
    if (request->hasParam("IPsta", true))
    {
      const AsyncWebParameter *p = request->getParam("IPsta", true);

      if(p->value() != ""){
      configData.setIPsta( p->value());
      }

      Serial.printf("POSTValue[%s]: %s\n", p->name().c_str(), p->value().c_str());
    }
    else{
        configData.setIPsta("");
        Serial.println("IPsta=off");
      }

         // Check POST mqtt_server
    if (request->hasParam("mqtt_server", true))
    {
      const AsyncWebParameter *p = request->getParam("mqtt_server", true);

      if(p->value() != ""){
      configData.setMqttServer( p->value());
      }

      Serial.printf("POSTValue[%s]: %s\n", p->name().c_str(), p->value().c_str());
    }
    else{
        configData.setMqttServer("");
        Serial.println("mqtt_server=off");
      }

    // Check POST mqtt_port
    if (request->hasParam("mqtt_port", true))
    {
      const AsyncWebParameter *p = request->getParam("mqtt_port", true);

      if(p->value() != ""){
      configData.setMqttPort( p->value().toInt());
      }

      Serial.printf("POSTValue[%s]: %s\n", p->name().c_str(), p->value().c_str());
    }
    else{
        configData.setMqttPort(0);
        Serial.println("mqtt_port=off");
      }

    // Check POST mqtt_user
    if (request->hasParam("mqtt_user", true))
    {
      const AsyncWebParameter *p = request->getParam("mqtt_user", true);

      if(p->value() != ""){
      configData.setMqttUser( p->value());
      }

      Serial.printf("POSTValue[%s]: %s\n", p->name().c_str(), p->value().c_str());
    }
    else{
        configData.setMqttUser("");
        Serial.println("mqtt_user=off");
      }

     // Check POST mqtt_pass
    if (request->hasParam("mqtt_pass", true))
    {
      const AsyncWebParameter *p = request->getParam("mqtt_pass", true);

      if(p->value() != ""){
      configData.setMqttPass( p->value());
      }

      Serial.printf("POSTValue[%s]: %s\n", p->name().c_str(), p->value().c_str());
    }
    else{
        configData.setMqttPass("");
        Serial.println("mqtt_pass=off");
      } 
   
    // Guardamos los cambios
    configData.saveChange();

    AsyncWebServerResponse *response = request->beginResponse(200, "text/html", "<h2>Reiniciando...</h2>");
    request->send(response); 

    ESP.restart(); });

  server.on("/reset", HTTP_GET, [](AsyncWebServerRequest *request)
            { 
              // Borra todas las claves del espacio de nombres en memoria
              eraseFlash("config");
              request->send(200, "text/html", "<h2>Restableciendo todos los valores...</h2>"); 
              
              //vTaskDelay(10);
              ESP.restart(); });

  server.on("/reboot", HTTP_GET, [](AsyncWebServerRequest *request)
            { 
              // Reinicia el ESP32
              request->send(200, "text/html", "<h2>Reiniciando el ESP32...</h2>"); 
              
              //vTaskDelay(10);
              ESP.restart(); });

  // /update inicializa el módulo de actualización de firmware OTA
  ElegantOTA.begin(&server);
  server.begin();

  write_log("Servidor HTTP e interfaz OTA del Gateway listos.");
}

#endif // SERVER_FUNCTIONS_H