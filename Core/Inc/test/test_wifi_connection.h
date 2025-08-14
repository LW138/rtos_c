/**
 * @file    test_wifi_connection.h
 * @brief   this test checks if the WiFi module can connect to a network
 * (network defined in test needs to be configured in test_wifi_connection.c)
 */

#ifndef RTOS_TEST_WIFI_CONNECTION_H
#define RTOS_TEST_WIFI_CONNECTION_H

#include "es_wifi.h"
#include "wifi.h"

/* * @brief Connects to the WiFi network defined in test_wifi_connection.c
 * and tests the connection by obtaining the IP address.
 * @return WIFI_STATUS_OK if connection was successful, otherwise an error status.
 */
WIFI_Status_t WiFi_ConnectAndTest(void);
WIFI_Status_t WiFi_TestConnection(void);
#endif //RTOS_TEST_WIFI_CONNECTION_H
