/**
* @file    mqtt/mqtt.h
 * @brief   MQTT client interface for RTOS
 * @details   This module provides an interface for MQTT client operations
 *             including initialization, publishing, subscribing, and handling messages.
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
 *
 */

#ifndef RTOS_MQTT_H
#define RTOS_MQTT_H

#define SUCCESS MQTTCLIENT_SUCCESS
#include "MQTTClient.h"
#undef SUCCESS

/**
 * Initializes the WiFi module and establishes a connection to the network.
 */
void wifi_init(void);

/**
 * Initializes the MQTT client and connects to the MQTT broker.
 * @param client Pointer to the MQTTClient structure
 * @return 0 on success, otherwise error code
 */
int mqtt_init(MQTTClient *client);

/**
 * Deinitializes the MQTT client and disconnects from the broker.
 * @param client Pointer to the MQTTClient structure
 */
void mqtt_deinit(MQTTClient *client);

/**
 * Publishes a message to a specific MQTT topic.
 * @param client Pointer to the MQTTClient structure
 * @param topicName Name of the topic
 * @param payload Message payload (string)
 * @return 0 on success, otherwise error code
 */
int mqtt_publish(MQTTClient *client, const char *topicName, const char *payload);

/**
 * Subscribes to a specific MQTT topic and sets a message handler.
 * @param client Pointer to the MQTTClient structure
 * @param topicName Name of the topic
 * @param message_handler Callback function for received messages
 * @return 0 on success, otherwise error code
 */
int mqtt_subscribe(MQTTClient *client, const char *topicName, messageHandler message_handler);

/**
 * Yields the MQTT client for a specified time to process incoming messages.
 * @param client Pointer to the MQTTClient structure
 * @param timeout_ms Timeout in milliseconds
 */
void mqtt_yield(MQTTClient *client, int timeout_ms);

/**
 * Main MQTT task loop for handling MQTT operations.
 */
void mqtt_task();

#endif //RTOS_MQTT_H