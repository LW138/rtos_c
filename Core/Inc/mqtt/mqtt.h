//
// Created by Niklas Rotter on 13.08.25.
//

#ifndef RTOS_MQTT_H
#define RTOS_MQTT_H

#define SUCCESS MQTTCLIENT_SUCCESS
#include "MQTTClient.h"
#undef SUCCESS

void wifi_init(void);
int mqtt_init(MQTTClient *client);
void mqtt_deinit(MQTTClient *client);
int mqtt_publish(MQTTClient *client, const char *topicName, const char *payload);
int mqtt_subscribe(MQTTClient *client, const char *topicName, messageHandler message_handler);
void mqtt_yield(MQTTClient *client, int timeout_ms);
void mqtt_task();

#endif //RTOS_MQTT_H