/**
 * @file page_config.h
 * @brief Plantilla HTML y estilos CSS almacenados en Flash (PROGMEM) para el Gateway.
 * @details Ofrece la interfaz web de configuración del Gateway con ajustes de red WiFi y
 *          servidor MQTT Broker, integrando barra de navegación superior a la interfaz OTA (/update)
 *          y a la consola de logs (/log).
 */

#ifndef PAGE_CONFIG_H
#define PAGE_CONFIG_H

#include <Arduino.h>

const char config_page_css[] = R"rawliteral(
  html, body { display: flex; flex-direction: column; align-items: center; font-family: 'Segoe UI', Arial, sans-serif; margin:0; padding:0; background: #f1f5f9; }
  .navbar { width: 100%; background-color: #0f172a; display: flex; justify-content: center; box-shadow: 0 2px 5px rgba(0,0,0,0.2); }
  .navbar a { color: #f8fafc; padding: 14px 24px; text-decoration: none; font-weight: 600; transition: background 0.3s; }
  .navbar a:hover { background-color: #1e293b; color: #38bdf8; }
  .form { border: 1px solid #cbd5e1; background: white; margin-top: 30px; border-radius: 8px; width: 90%; max-width: 500px; box-shadow: 0 4px 6px -1px rgba(0,0,0,0.1); }
  .formcontainer { padding: 24px; text-align:left; }
  input[type=text], input[type=password], input[type=number] { width: 100%; padding: 10px; margin: 8px 0 16px 0; border: 1px solid #94a3b8; box-sizing: border-box; border-radius: 4px; }
  .button-save { background-color: #0284c7; color: white; padding: 12px; border: none; width: 100%; font-size: 16px; font-weight: bold; border-radius: 4px; cursor: pointer; transition: background 0.3s; }
  .button-save:hover { background-color: #0369a1; }
  h1 { text-align:center; font-size: 20px; color: #0f172a; margin-top: 0; }
  .checkbox-container { display: flex; align-items: center; margin-bottom: 16px; }
  .checkbox-container input { margin-right: 10px; }
  h2 { font-size: 16px; color: #0369a1; border-bottom: 2px solid #e2e8f0; padding-bottom: 6px; margin-top: 10px; }
)rawliteral";

const char config_page_html[] = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>ESP32 - Valvulas riego y gateway LoRa v2</title>
  <link rel="stylesheet" type="text/css" href="/ESPControl.css">
</head>
<body>
  <div class="navbar">
    <a href="/">Configuración</a>
    <a href="/update" target="_blank">Actualización OTA</a>
    <a href="/log" target="_blank">Ver Logs</a>
  </div>
  
  <div class="form">
    <div class="formcontainer">
      <h1>ESP32 - Valvulas riego y gateway LoRa v2</h1>
      <form action="/change_conf" method="POST">
        <h2>Parámetros Red WiFi</h2>
        <label>SSID Punto de Acceso (AP):</label>
        <input type="text" name="ssidAP" value="%SSID_AP%">
        
        <label>Contraseña AP:</label>
        <input type="password" name="passAP" value="%PASS_AP%">
        
        <label>IP AP:</label>
        <input type="text" name="IPap" value="%IP_AP%">
        
        <div class="checkbox-container">
          <input id="check_wifi" type="checkbox" name="activate_wifi" %CHECK_WIFI% />
          <label for="check_wifi">Activar Modo Cliente WiFi (STA)</label>
        </div>
        
        <label>SSID Red WiFi:</label>
        <input type="text" name="ssidSTA" value="%SSID_STA%">
        
        <label>Contraseña Red WiFi:</label>
        <input type="password" name="passSTA" value="%PASS_STA%">
        
        <label>IP Estática STA:</label>
        <input type="text" name="IPsta" value="%IP_STA%">
        
        <h2>Parámetros Broker MQTT Home Assistant</h2>
        <label>IP Servidor MQTT:</label>
        <input type="text" name="mqtt_server" value="%MQTT_SERVER%">
        
        <label>Puerto MQTT:</label>
        <input type="number" name="mqtt_port" value="%MQTT_PORT%">
        
        <label>Usuario MQTT:</label>
        <input type="text" name="mqtt_user" value="%MQTT_USER%">
        
        <label>Contraseña MQTT:</label>
        <input type="password" name="mqtt_pass" value="%MQTT_PASS%">
        
        <button type="submit" class="button-save">Guardar Configuración y Reiniciar</button>
      </form>
    </div>
  </div>
</body>
</html>
)rawliteral";

#endif // PAGE_CONFIG_H