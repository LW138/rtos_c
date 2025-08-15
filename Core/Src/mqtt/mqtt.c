//
// Created by Niklas Rotter on 13.08.25.
//

#include "../../Inc/mqtt/mqtt.h"
#include "SEGGER_SYSVIEW.h"
#include "stm32l4xx_hal.h"
#include "es_wifi.h"
#include "es_wifi_io.h"
#include "wifi.h"
#include "es_wifi_conf.h"
#include "mqtt/network.h"
#include <string.h>
#include <stdlib.h>

#define SUCCESS MQTTCLIENT_SUCCESS
#include "MQTTClient.h"
#undef SUCCESS


// === WiFi Konfiguration ===
#define WIFI_SSID         "EZSE_MQTT_PROJECTS"
#define WIFI_PW           "esze2025"


// === MQTT Konfiguration ===
//#define MQTT_BROKER_IP        "192.168.178.10"
#define MQTT_BROKER_IP        "192.168.189.3"
#define MQTT_BROKER_PORT      1883
#define MQTT_BROKER_USER      "ezse"
#define MQTT_BROKER_PW        "ezse2025"
#define MQTT_BROKER_CLIENT_ID "MP34DT01"   // Dein Sensorname
#define MQTT_KEEP_ALIVE       60           // Sekunden

static unsigned char sendbuf[512], readbuf[512];
Network network;

int mqtt_init(MQTTClient *client)
{
    // Initialisiere WiFi
    WIFI_Status_t status;

    // WiFi Modul initialisieren
    status = WIFI_Init();
    if (status != WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("WiFi Initialization failed!");
        return -1;
    }

    SEGGER_SYSVIEW_PrintfHost("WiFi Initialization successful.");
    uint8_t  MAC_Addr[6] = {0};
    if(WIFI_GetMAC_Address(MAC_Addr, sizeof(MAC_Addr)) == WIFI_STATUS_OK)
    {

    }

    // Verbindung zum WLAN herstellen
    status = WIFI_Connect(WIFI_SSID, WIFI_PW, WIFI_ECN_WPA2_PSK);
    if (status != WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("WiFi connection failed!");
        return -1;
    }

    SEGGER_SYSVIEW_PrintfHost("Connected to WiFi network '%s'.", WIFI_SSID);

    // IP-Adresse abfragen und ausgeben
    char ip[16];
    status = WIFI_GetIP_Address(ip, sizeof(ip));
    if (status == WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("Obtained IP address: %s", ip);
    }
    else
    {
        SEGGER_SYSVIEW_PrintfHost("Failed to get IP address.");
    }

    

    NewNetwork(&network);
    MQTTClientInit(client, &network, 1000, sendbuf, sizeof(sendbuf), readbuf, sizeof(readbuf));
    SEGGER_SYSVIEW_PrintfHost("MQTT Client initialized successfully.");

    // Netzwerkverbindung zum MQTT-Broker herstellen
    if (ConnectNetwork(&network, MQTT_BROKER_IP, MQTT_BROKER_PORT) == 0)
    {
        SEGGER_SYSVIEW_PrintfHost("Connected to MQTT Broker at %s:%d.", MQTT_BROKER_IP, MQTT_BROKER_PORT);

        // MQTT Connect-Optionen setzen
        MQTTPacket_connectData options = MQTTPacket_connectData_initializer;
        options.clientID.cstring = MQTT_BROKER_CLIENT_ID;
        options.username.cstring = MQTT_BROKER_USER;
        options.password.cstring = MQTT_BROKER_PW;
        options.keepAliveInterval = MQTT_KEEP_ALIVE;
        options.cleansession = 1;

        // Mit dem Broker verbinden
        if (MQTTConnect(client, &options) == SUCCESS)
        {
            SEGGER_SYSVIEW_PrintfHost("MQTT Connect successful.");
            client->isconnected = 1; // Verbindung erfolgreich
            
        }
        else
        {
            SEGGER_SYSVIEW_PrintfHost("MQTT Connect failed.");
            return -1;
        }
    }
    else
    {
        SEGGER_SYSVIEW_PrintfHost("Failed to connect to MQTT Broker.");
        return -1;
    }

    return 1;
}

void mqtt_deinit(MQTTClient *client)
{
    if (client->isconnected)
    {
        // MQTT-Verbindung trennen
        MQTTDisconnect(client);
        client->isconnected = 0;
        SEGGER_SYSVIEW_PrintfHost("MQTT disconnected.");
    }

    // Netzwerkverbindung schließen
    //disconnect(&client->ipstack);
    //SEGGER_SYSVIEW_PrintfHost("Network disconnected.");

    // WiFi Modul zurücksetzen
    WIFI_Disconnect();
    SEGGER_SYSVIEW_PrintfHost("WiFi disconnected.");
}

int mqtt_publish(MQTTClient *client, const char *topicName, const char *payload)
{
    MQTTMessage message;
    message.qos = 2;
    message.retained = 0;
    message.payload = (void *)payload;
    message.payloadlen = strlen(payload);

    int rc = MQTTPublish(client, topicName, &message);
    if (rc != SUCCESS)
    {
        SEGGER_SYSVIEW_PrintfHost("MQTT Publish failed with code: %d", rc);
        return rc;
    }

    return SUCCESS;
}

int mqtt_subscribe(MQTTClient *client, const char *topicName, messageHandler message_handler)
{
    int rc = MQTTSubscribe(client, topicName, 2, message_handler);
    if (rc != SUCCESS)
    {
        SEGGER_SYSVIEW_PrintfHost("MQTT Subscribe failed with code: %d", rc);
        return rc;
    }

    return SUCCESS;
}

void mqtt_yield(MQTTClient *client, int timeout_ms)
{
    // MQTT Client auf eingehende Nachrichten prüfen
    int rc = MQTTYield(client, timeout_ms);
    if (rc != SUCCESS)
    {
        SEGGER_SYSVIEW_PrintfHost("MQTT Yield failed with code: %d", rc);
    }
}
