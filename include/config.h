#ifndef _CONFIG_H_
#define _CONFIG_H_

#include <Arduino.h>
#include <wifi.h>

#include <ArduinoJson.h>

#include "save_flash.h"
#include "config_init.h"
#include "debug_utils.h"

class Config
{
private:
    wifi_mode_t wifiType;

    // Constates conexion STA wifi
    String ssidSTA;
    String passSTA;

    // Constates conexion PA wifi
    String ssidAP;
    String passAP;

    String hostname;

    IPAddress IPsta;
    IPAddress gateway;
    IPAddress subnet;

    IPAddress IPap;

    String dataConfigMemory;

    IPAddress mqtt_server;
    uint16_t mqtt_port;
    String mqtt_user;
    String mqtt_pass;

    // Metodos serializar y deserializar la configuracion
    String SerializeObject()
    {
        String json;

        JsonDocument doc;

        doc["wifiType"] = wifiType;
        doc["ssidSTA"] = ssidSTA;
        doc["ssidAP"] = ssidAP;
        doc["passSTA"] = passSTA;
        doc["passAP"] = passAP;

        doc["host"] = hostname;

        doc["_IPap"] = IPap;
        doc["_IPsta"] = IPsta;
        doc["_gateway"] = gateway;
        doc["_subnet"] = subnet;

        doc["mqtt_server"] = mqtt_server;
        doc["mqtt_port"] = mqtt_port;
        doc["mqtt_user"] = mqtt_user;
        doc["mqtt_pass"] = mqtt_pass;

        serializeJson(doc, json);

        DEBUG_PRINT(json);

        return json;
    }

    void DeserializeObject(String json)
    {
        JsonDocument doc;

        DeserializationError error = deserializeJson(doc, json);
        if (error)
        {
            return;
        }

        setWifiType(doc["wifiType"]);

        setSsidSTA(doc["ssidSTA"]);
        setSsidAP(doc["ssidAP"]);
        setPassSTA(doc["passSTA"]);
        setPassAP(doc["passAP"]);

        setHost(doc["host"]);

        setIPap(doc["_IPap"]);

        setIPsta(doc["_IPsta"]);
        setGateway(doc["_gateway"]);
        setSubnet(doc["_subnet"]);

        setMqttServer(doc["mqtt_server"]);
        setMqttPort(doc["mqtt_port"]);
        setMqttUser(doc["mqtt_user"]);
        setMqttPass(doc["mqtt_pass"]);
    }

public:
    Config()
    {
        if (!existKey("config", "config"))
        {

            wifiType = initWifiType;

            ssidSTA = initSsidSTA;
            passSTA = initPassSTA;

            ssidAP = initSsidAP;
            passAP = initPassAP;

            hostname = initHost;

            IPap = initIPap;

            IPsta = initIPsta;
            gateway = initGateway;
            subnet = initSubnet;

            mqtt_server = init_mqtt_server;
            mqtt_port = init_mqtt_port;
            mqtt_user = init_mqtt_user;
            mqtt_pass = init_mqtt_pass;

            saveChange();
        }
        else
        {
            DeserializeObject(readMemFlash("config", "config"));
        }

        DEBUG_PRINT("Configuracion de red= " + readMemFlash("config", "config"));
    };

    /* static Config *getConfig()
    {
        static Config config;

        return &config;
    } */

    void saveChange() { saveMemFlash("config", "config", SerializeObject()); };

    void setWifiType(wifi_mode_t type) { wifiType = type; };

    void setSsidSTA(String ssid) { ssidSTA = ssid; };
    void setSsidAP(String ssid) { ssidAP = ssid; };
    void setPassSTA(String pass) { passSTA = pass; };
    void setPassAP(String pass) { passAP = pass; };

    void setHost(String host) { hostname = host; };

    void setIPsta(String _IP) { IPsta.fromString(_IP); };
    void setGateway(String _gateway) { gateway.fromString(_gateway); };
    void setSubnet(String _subnet) { subnet.fromString(_subnet); };

    void setIPap(String _IP) { IPap.fromString(_IP); };

    void setMqttServer(String _server) { mqtt_server.fromString(_server); };
    void setMqttPort(uint16_t _port) { mqtt_port = _port; };
    void setMqttUser(String _user) { mqtt_user = _user; };
    void setMqttPass(String _pass) { mqtt_pass = _pass; };

    ////////////////////////////////////////////////////////////////////

    wifi_mode_t getWifiType() const { return wifiType; };

    const char *getSsidSTA() const { return ssidSTA.c_str(); };
    const char *getSsidAP() const { return ssidAP.c_str(); };
    const char *getPassSTA() const { return passSTA.c_str(); };
    const char *getPassAP() const { return passAP.c_str(); };

    const char *getHost() const { return hostname.c_str(); };

    const IPAddress getIPap() const { return IPap; };

    const IPAddress getIPsta() const { return IPsta; };
    const IPAddress getGateway() const { return gateway; };
    const IPAddress getSubnet() const { return subnet; };

    const IPAddress getMqttServer() const { return mqtt_server; };
    uint16_t getMqttPort() const { return mqtt_port; };
    const char *getMqttUser() const { return mqtt_user.c_str(); };
    const char *getMqttPass() const { return mqtt_pass.c_str(); };
};

#endif //_CONFIG_H_