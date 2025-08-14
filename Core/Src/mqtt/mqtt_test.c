//
// Created by Niklas Rotter on 07.08.25.
//

#include "mqtt/mqtt_test.h"
#include "SEGGER_SYSVIEW.h"
#include "stm32l4xx_hal.h"
#include "es_wifi.h"
#include "es_wifi_io.h"
#include "wifi.h"
#include "es_wifi_conf.h"
#include "mqtt/network.h"

#define SUCCESS MQTTCLIENT_SUCCESS
#include "MQTTClient.h"
#undef SUCCESS



#include <string.h>
#include <stdlib.h>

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

void messageArrived(MessageData* data)
{
    // Puffer für Topic und Payload
    char topicBuf[128];
    char payloadBuf[256];

    // Topic kopieren und nullterminieren
    int topicLen = (data->topicName->lenstring.len < sizeof(topicBuf) - 1) ? data->topicName->lenstring.len : sizeof(topicBuf) - 1;
    memcpy(topicBuf, data->topicName->lenstring.data, topicLen);
    topicBuf[topicLen] = '\0';

    // Payload kopieren und nullterminieren
    int payloadLen = (data->message->payloadlen < sizeof(payloadBuf) - 1) ? data->message->payloadlen : sizeof(payloadBuf) - 1;
    memcpy(payloadBuf, data->message->payload, payloadLen);
    payloadBuf[payloadLen] = '\0';

    // Jetzt normale Strings ausgeben
    SEGGER_SYSVIEW_PrintfHost("Message arrived on topic: %s", topicBuf);
    SEGGER_SYSVIEW_PrintfHost("Payload: %s", payloadBuf);
}



void WiFi_ConnectAndTest(void)
{
    WIFI_Status_t status;

    // WiFi Modul initialisieren
    status = WIFI_Init();
    if (status != WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("WiFi Initialization failed!\r\n");
        return;
    }

    SEGGER_SYSVIEW_PrintfHost("WiFi Initialization successful.\r\n");
    uint8_t  MAC_Addr[6] = {0};
    if(WIFI_GetMAC_Address(MAC_Addr, sizeof(MAC_Addr)) == WIFI_STATUS_OK)
    {

    }

    // Verbindung zum WLAN herstellen
    status = WIFI_Connect(WIFI_SSID, WIFI_PW, WIFI_ECN_WPA2_PSK);
    if (status != WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("WiFi connection failed!\r\n");
        return;
    }

    SEGGER_SYSVIEW_PrintfHost("Connected to WiFi network '%s'.\r\n", WIFI_SSID);

    // IP-Adresse abfragen und ausgeben
    char ip[16];
    status = WIFI_GetIP_Address(ip, sizeof(ip));
    if (status == WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("Obtained IP address: %s\r\n", ip);
    }
    else
    {
        SEGGER_SYSVIEW_PrintfHost("Failed to get IP address.\r\n");
    }



    MQTTClient client;
    Network network;
    unsigned char sendbuf[80], readbuf[80];
    NewNetwork(&network);
    MQTTClientInit(&client, &network, 1000, sendbuf, sizeof(sendbuf), readbuf, sizeof(readbuf));
    SEGGER_SYSVIEW_PrintfHost("MQTT Client initialized successfully.\r\n");

    // Netzwerkverbindung zum MQTT-Broker herstellen
    if (ConnectNetwork(&network, MQTT_BROKER_IP, MQTT_BROKER_PORT) == 0)
    {
        SEGGER_SYSVIEW_PrintfHost("Connected to MQTT Broker at %s:%d.\r\n", MQTT_BROKER_IP, MQTT_BROKER_PORT);

        // MQTT Connect-Optionen setzen
        MQTTPacket_connectData options = MQTTPacket_connectData_initializer;
        options.clientID.cstring = MQTT_BROKER_CLIENT_ID;
        options.username.cstring = MQTT_BROKER_USER;
        options.password.cstring = MQTT_BROKER_PW;
        options.keepAliveInterval = MQTT_KEEP_ALIVE;
        options.cleansession = 1;

        // Mit dem Broker verbinden
        if (MQTTConnect(&client, &options) == SUCCESS)
        {
            SEGGER_SYSVIEW_PrintfHost("MQTT Connect successful.\r\n");
            client.isconnected = 1; // Verbindung erfolgreich

            // Hier kannst du weitere MQTT-Operationen durchführen (z.B. Publish, Subscribe)
            int rc = 0;
            if ((rc = MQTTSubscribe(&client, "test1", 2, messageArrived)) != 0)
                SEGGER_SYSVIEW_PrintfHost("Return code from MQTT subscribe is %d\n", rc);

            int count = 0;
            while (++count)
            {
                MQTTMessage message;
                char payload[30];

                message.qos = 1;
                message.retained = 0;
                message.payload = payload;
                sprintf(payload, "message number %d", count);
                message.payloadlen = strlen(payload);

                if ((rc = MQTTPublish(&client, "test2", &message)) != 0)
                    printf("Return code from MQTT publish is %d\n", rc);
            }

            // Verbindung trennen
            disconnect(&network);
            SEGGER_SYSVIEW_PrintfHost("Disconnected from MQTT Broker.\r\n");
        }
        else
        {
            SEGGER_SYSVIEW_PrintfHost("MQTT Connect failed.\r\n");
        }
    }
    else
    {
        SEGGER_SYSVIEW_PrintfHost("Failed to connect to MQTT Broker.\r\n");
    }




}