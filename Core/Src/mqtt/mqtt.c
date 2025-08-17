/**
 * @file    mqtt.c
 * @brief   MQTT client implementation for RTOS
 * @ingroup MQTT
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
*/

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
#include "ipc/message_queue.h"
#undef SUCCESS

extern MQTTClient client; // MQTT client instance
extern MessageQueue_t send_peak_queue; // Message queue for sending data
extern MessageQueue_t send_threshold_queue; // Message queue for sending threshold data
extern MessageQueue_t send_status_queue; // Message queue for sending status updates

// === WiFi Konfiguration ===
#define WIFI_SSID         "EZSE_MQTT_PROJECTS"
#define WIFI_PW           "esze2025"


// === MQTT Konfiguration ===
//#define MQTT_BROKER_IP        "192.168.178.10"
#define MQTT_BROKER_IP        "192.168.189.3"
#define MQTT_BROKER_PORT      1883
#define MQTT_BROKER_USER      "ezse"
#define MQTT_BROKER_PW        "ezse2025"
#define MQTT_BROKER_CLIENT_ID "MP34DT01"   // Sensorname
#define MQTT_KEEP_ALIVE       60           // Sekunden

static unsigned char sendbuf[256], readbuf[256];
Network network;

void wifi_init(){
    WIFI_Status_t status;

    // Initialize the WiFi module
    status = WIFI_Init();
    if (status != WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("WiFi Initialization failed!");
        return;
    }

    SEGGER_SYSVIEW_PrintfHost("WiFi Initialization successful.");

    // Connect to the WiFi network
    status = WIFI_Connect(WIFI_SSID, WIFI_PW, WIFI_ECN_WPA2_PSK);
    if (status != WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("WiFi connection failed!");
        return;
    }

    SEGGER_SYSVIEW_PrintfHost("Connected to WiFi network");

    // Get the IP address
    char ip[16];
    status = WIFI_GetIP_Address(ip, sizeof(ip));
    if (status != WIFI_STATUS_OK)
    {
        SEGGER_SYSVIEW_PrintfHost("Failed to get IP address.");
    }

}
int mqtt_init(MQTTClient *client)
{
    // Initialize the WiFi module and connect to the network
    wifi_init();

    // Init the network and MQTT client
    NewNetwork(&network);
    MQTTClientInit(client, &network, 1000, sendbuf, sizeof(sendbuf), readbuf, sizeof(readbuf));
    SEGGER_SYSVIEW_PrintfHost("MQTT Client initialized successfully.");

    // Connect to the MQTT broker
    if (ConnectNetwork(&network, MQTT_BROKER_IP, MQTT_BROKER_PORT) == 0)
    {
        SEGGER_SYSVIEW_PrintfHost("Connected to MQTT Broker");

        // Set up the MQTT connection options
        MQTTPacket_connectData options = MQTTPacket_connectData_initializer;
        options.clientID.cstring = MQTT_BROKER_CLIENT_ID;
        options.username.cstring = MQTT_BROKER_USER;
        options.password.cstring = MQTT_BROKER_PW;
        options.keepAliveInterval = MQTT_KEEP_ALIVE;
        options.cleansession = 1;

        // Set the MQTT client to use the network
        if (MQTTConnect(client, &options) == SUCCESS)
        {
            SEGGER_SYSVIEW_PrintfHost("MQTT Connect successful.");
            client->isconnected = 1;
            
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
        // Disconnect from the MQTT broker
        MQTTDisconnect(client);
        client->isconnected = 0;
        SEGGER_SYSVIEW_PrintfHost("MQTT disconnected.");
    }

    // Disconnect from the network
    WIFI_Disconnect();
    SEGGER_SYSVIEW_PrintfHost("WiFi disconnected.");
}

int mqtt_publish(MQTTClient *client, const char *topicName, const char *payload)
{
    // init the MQTT message
    MQTTMessage message;
    message.qos = 1;
    message.retained = 0;
    message.payload = (void *)payload;
    message.payloadlen = strlen(payload);

    // Publish the message to the specified topic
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
    // Subscribe to the specified topic
    int rc = MQTTSubscribe(client, topicName, 1, message_handler);
    if (rc != SUCCESS)
    {
        SEGGER_SYSVIEW_PrintfHost("MQTT Subscribe failed with code: %d", rc);
        return rc;
    }

    return SUCCESS;
}

void mqtt_yield(MQTTClient *client, int timeout_ms)
{
    // MQTT yield to process incoming messages and maintain the connection
    int rc = MQTTYield(client, timeout_ms);
    if (rc != SUCCESS)
    {
        SEGGER_SYSVIEW_PrintfHost("MQTT Yield failed with code: %d", rc);
    }
}

// Main MQTT task loop
// This function continuously checks for incoming messages and publishes data from the message queues.
// It also handles reconnections to the MQTT broker if the connection is lost.
void mqtt_task()
{
    uint32_t value = 0;
    const char *input;
    while (1) {
        // Check if the MQTT client is connected
        if (MQTTIsConnected(&client)) {
            // Write messages from the message queues to the MQTT broker
            while (receive_from_message_queue(&send_peak_queue, &value, sizeof(value)) == 0) {
                char msg[12];
                int n = snprintf(msg, sizeof(msg), "%lu", (unsigned long)value);
                mqtt_publish(&client, "/ezse/sensor/mp34dt01/peakdetected", msg);
            }

            while (receive_from_message_queue(&send_threshold_queue, &value, sizeof(value)) == 0) {
                char msg[12];
                int n = snprintf(msg, sizeof(msg), "%lu", (unsigned long)value);
                mqtt_publish(&client, "/ezse/sensor/mp34dt01/treshold", msg);
            }

            while (receive_from_message_queue(&send_status_queue, &input, sizeof(input)) == 0) {
                mqtt_publish(&client, "/ezse/sensor/mp34dt01/status", input);
            }

            // Yield the MQTT client to process incoming messages
            mqtt_yield(&client, 1000);
        } else {
            // If the MQTT client is not connected, attempt to reconnect
            SEGGER_SYSVIEW_PrintfHost("MQTT Client not connected, attempting to reconnect...");
            if (mqtt_init(&client) != 1) {
                SEGGER_SYSVIEW_PrintfHost("Reconnection failed, retrying in 5 seconds...");
                HAL_Delay(5000);
            }
        }
    }
}
