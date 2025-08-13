
#include "test/test_wifi_connection.h"
#include "SEGGER_SYSVIEW.h"


#define WIFI_SSID         "EZSE_MQTT_PROJECTS"
#define WIFI_PW           "esze2025"

WIFI_Status_t WiFi_ConnectAndTest(void)
{
    WIFI_Status_t status;

    // WiFi Modul initialisieren
    status = WIFI_Init();
    if (status != WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("WiFi Initialization failed!");
        return WIFI_STATUS_ERROR;
    }

    SEGGER_SYSVIEW_PrintfHost("WiFi Initialization successful.");
    uint8_t  MAC_Addr[6] = {0};
    if(WIFI_GetMAC_Address(MAC_Addr, sizeof(MAC_Addr)) == WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("MAC Address: %02X:%02X:%02X:%02X:%02X:%02X",
                                  MAC_Addr[0], MAC_Addr[1], MAC_Addr[2],
                                  MAC_Addr[3], MAC_Addr[4], MAC_Addr[5]);
    }
    else
    {
        SEGGER_SYSVIEW_PrintfHost("Failed to get MAC address.");
        return WIFI_STATUS_ERROR;
    }

    // Verbindung zum WLAN herstellen
    status = WIFI_Connect(WIFI_SSID, WIFI_PW, WIFI_ECN_WPA2_PSK);
    if (status != WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("WiFi connection failed!");
        return WIFI_STATUS_ERROR;
    }

    SEGGER_SYSVIEW_PrintfHost("Connected to WiFi network EZSE_MQTT_PROJECTS");

    // IP-Adresse abfragen und ausgeben
    char ip[16];
    status = WIFI_GetIP_Address(ip, sizeof(ip));
    if (status == WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("Obtained IP address: %d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
    }
    else
    {
        SEGGER_SYSVIEW_PrintfHost("Failed to get IP address.");
        return WIFI_STATUS_ERROR;
    }


    return WIFI_STATUS_OK;
}


WIFI_Status_t WiFi_TestConnection(void)
{
    uint8_t thm_ip[4];
    int32_t ping_results[5];  // Array für 5 Ping-Ergebnisse
    WIFI_Status_t status;

    SEGGER_SYSVIEW_PrintfHost("Resolving IP address for 'www.thm.de'...");

    status = WIFI_GetHostAddress("www.thm.de", thm_ip, sizeof(thm_ip));
    if (status != WIFI_STATUS_OK) {
        SEGGER_SYSVIEW_PrintfHost("Failed to resolve www.thm.de: %d", status);
        return status;
    }

    SEGGER_SYSVIEW_PrintfHost("THM IP Address: %d.%d.%d.%d", thm_ip[0], thm_ip[1], thm_ip[2], thm_ip[3]);

    SEGGER_SYSVIEW_PrintfHost("Pinging THM IP address...");

    status = WIFI_Ping(thm_ip, 5, 1000, ping_results);

    if (status == WIFI_STATUS_OK) {
        SEGGER_SYSVIEW_PrintfHost("Ping successful. Results:");
        for (int i = 0; i < 5; i++) {
            if (ping_results[i] >= 0) {
                SEGGER_SYSVIEW_PrintfHost("  Ping %d: %ld ms", i + 1, ping_results[i]);
            } else {
                SEGGER_SYSVIEW_PrintfHost("  Ping %d: timeout/failed", i + 1);
                return WIFI_STATUS_TIMEOUT;
            }
        }
    }


    return WIFI_STATUS_OK;
}