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


#include <string.h>
#include <stdlib.h>

// === WiFi Konfiguration ===
#define WIFI_SSID         "EZSE_MQTT_PROJECTS"
#define WIFI_PW           "esze2025"


// === MQTT Konfiguration ===
#define MQTT_BROKER_IP        "192.168.178.10"
#define MQTT_BROKER_PORT      1883
#define MQTT_BROKER_USER      "ezse"
#define MQTT_BROKER_PW        "ezse2025"
#define MQTT_BROKER_CLIENT_ID "MP34DT01"   // Dein Sensorname
#define MQTT_KEEP_ALIVE       60           // Sekunden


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
}