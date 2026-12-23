#include "test/test_mqtt.h"
#include "es_wifi.h"
#include "wifi.h"
#include "SEGGER_SYSVIEW.h"
#include "mqtt/network.h"
#include "test/test_wifi_connection.h"

#define SUCCESS MQTTCLIENT_SUCCESS
#include "MQTTClient.h"
#undef SUCCESS

#define WIFI_SSID         "EZSE_MQTT_PROJECTS"
#define WIFI_PW           "esze2025"

// === WiFi Test Configuration ===
#define WIFI_SSID         "EZSE_MQTT_PROJECTS"
#define WIFI_PW           "esze2025"

// === MQTT Test Configuration ===
//#define MQTT_BROKER_IP        "192.168.178.10"
//#define MQTT_BROKER_IP        "192.168.189.3"
#define MQTT_BROKER_IP        "192.168.179.4"
#define MQTT_BROKER_PORT      1883
#define MQTT_BROKER_USER      "ezse"
#define MQTT_BROKER_PW        "ezse2025"
#define MQTT_BROKER_CLIENT_ID "MP34DT01"   // Dein Sensorname
#define MQTT_KEEP_ALIVE       60           // Sekunden

static char system_view_message_buffer[128];


void mqtt_message_arrived(MessageData* data)
{
    // Buffer for topic and payload
    char topicBuf[128];
    char payloadBuf[256];

    // copy topic name and null-terminate it
    int topicLen = (data->topicName->lenstring.len < sizeof(topicBuf) - 1) ? data->topicName->lenstring.len : sizeof(topicBuf) - 1;
    memcpy(topicBuf, data->topicName->lenstring.data, topicLen);
    topicBuf[topicLen] = '\0';

    // copy payload and null-terminate it
    int payloadLen = (data->message->payloadlen < sizeof(payloadBuf) - 1) ? data->message->payloadlen : sizeof(payloadBuf) - 1;
    memcpy(payloadBuf, data->message->payload, payloadLen);
    payloadBuf[payloadLen] = '\0';

    // Log the received message
    snprintf(system_view_message_buffer, sizeof(system_view_message_buffer),
             "Message arrived on topic: %s", topicBuf);
    const char *finalMsg = system_view_message_buffer;
    SEGGER_SYSVIEW_PrintfHost(finalMsg);

    SEGGER_SYSVIEW_PrintfHost(finalMsg);

    snprintf(system_view_message_buffer, sizeof(system_view_message_buffer),
             "Payload: %s", payloadBuf);

    SEGGER_SYSVIEW_PrintfHost(finalMsg);
}



void init_mqtt_test(void){
    // In order to use MQTT, WiFi needs to be set up correctly.
    // Test Preconditions:
    test_wifi_init();


    // Test
    unsigned char sendbuf[80], readbuf[80];
    MQTTClient client;
    Network network;
    NewNetwork(&network);

    // Initialize the MQTT client
    SEGGER_SYSVIEW_PrintfHost("Init MQTT Client...");
    MQTTClientInit(&client, &network, 1000, sendbuf, sizeof(sendbuf), readbuf, sizeof(readbuf));
    SEGGER_SYSVIEW_PrintfHost("MQTT Client initialized successfully");



    // Connect to the MQTT Broker
    if (ConnectNetwork(&network, MQTT_BROKER_IP, MQTT_BROKER_PORT) == 0)
    {
        snprintf(system_view_message_buffer, sizeof(system_view_message_buffer),
                 "Connected to Mqtt Broker %s", MQTT_BROKER_IP);
        const char *finalMsg = system_view_message_buffer;
        SEGGER_SYSVIEW_PrintfHost(finalMsg);


        // Set MQTT Connect options
        MQTTPacket_connectData options = MQTTPacket_connectData_initializer;
        options.clientID.cstring = MQTT_BROKER_CLIENT_ID;
        options.username.cstring = MQTT_BROKER_USER;
        options.password.cstring = MQTT_BROKER_PW;
        options.keepAliveInterval = MQTT_KEEP_ALIVE;
        options.cleansession = 1;

        // Connect to the MQTT Broker
        if (MQTTConnect(&client, &options) == SUCCESS)
        {
            SEGGER_SYSVIEW_PrintfHost("MQTT Connection successful");
            client.isconnected = 1;

            int rc = 0;
            if ((rc = MQTTSubscribe(&client, "test1", 2, mqtt_message_arrived)) != 0)
                SEGGER_SYSVIEW_PrintfHost("Return code from MQTT subscribe is %d", rc);

            int count = 0;
            while (count < 5)
            {
                MQTTMessage message;
                char payload[30];

                message.qos = 1;
                message.retained = 0;
                message.payload = payload;
                sprintf(payload, "message number %d", count);
                message.payloadlen = strlen(payload);

                if ((rc = MQTTPublish(&client, "test1", &message)) != 0) {
                    SEGGER_SYSVIEW_PrintfHost("Return code from MQTT subscribe is %d", rc);
                }else{
                    snprintf(system_view_message_buffer, sizeof(message), "Published message: %s", payload);
                    const char *finalMsg = system_view_message_buffer;
                    SEGGER_SYSVIEW_PrintfHost(finalMsg);
                }
                count++;
            }

            // Verbindung trennen
            disconnect(&network);
            SEGGER_SYSVIEW_PrintfHost("Disconnected from MQTT Broker.");
        }
        else
        {
            SEGGER_SYSVIEW_PrintfHost("MQTT Connect failed.");
        }
    }
    else
    {
        SEGGER_SYSVIEW_PrintfHost("Failed to connect to MQTT Broker.");
    }

    SEGGER_SYSVIEW_PrintfHost("MQTT Test completed.");

}




