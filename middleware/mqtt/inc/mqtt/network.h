/**
* @file    mqtt/network.h
 * @brief   Network interface for MQTT communication in RTOS
 * @details This module provides an interface for network operations such as reading,
 *          writing, and disconnecting from a network socket.
 *          It also includes timer functionality for managing timeouts.
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-02
 *

 */

#ifndef RTOS_NETWORK_H
#define RTOS_NETWORK_H
#include <stdint.h>

/**
 * Structure for timer objects.
 * Contains the system tick period and the timer end time.
 */
typedef struct Timer Timer;

struct Timer {
    unsigned long systick_period; ///< System tick period
    unsigned long end_time;       ///< End time of the timer
};

/**
 * Converts an IPv4 address string to a 4-byte array.
 * @param ip_str Pointer to the string containing the IPv4 address
 * @param ip Pointer to a 4-byte array to store the converted IP address
 * @return 0 on success, -1 if the format is invalid, -2 if any octet is out of range
 */
int string_to_ip4(const char *ip_str, uint8_t ip[4]);

/**
 * Initializes a timer object.
 * @param T Pointer to the timer object
 */
void TimerInit(Timer *T);

/**
 * Checks if the timer has expired.
 * @param T Pointer to the timer object
 * @return 1 if expired, otherwise 0
 */
char TimerIsExpired(Timer *T);

/**
 * Sets the timer for a specific timeout in milliseconds.
 * @param T Pointer to the timer object
 * @param timeout Timeout in milliseconds
 */
void TimerCountdownMS(Timer *T, unsigned int timeout);

/**
 * Sets the timer for a specific timeout in seconds.
 * @param T Pointer to the timer object
 * @param timeout Timeout in seconds
 */
void TimerCountdown(Timer *T, unsigned int timeout);

/**
 * Returns the remaining time of the timer in milliseconds.
 * @param T Pointer to the timer object
 * @return Remaining time in milliseconds
 */
int TimerLeftMS(Timer *T);

/**
 * Structure for network objects.
 * Contains the socket and function pointers for read, write, and disconnect operations.
 */
typedef struct Network Network;

struct Network
{
    int my_socket; ///< Socket descriptor
    int (*mqttread) (Network*, unsigned char*, int, int); ///< Function pointer for read operation
    int (*mqttwrite) (Network*, unsigned char*, int, int); ///< Function pointer for write operation
    void (*disconnect) (Network*); ///< Function pointer for disconnect operation
};

/**
 * Reads data from the network.
 * @param network Pointer to the network object
 * @param buffer Pointer to the data buffer to read into
 * @param len Length of the data to read
 * @param timeout_ms Timeout in milliseconds for the read operation
 * @return Number of bytes read on success, -1 on failure
 */
int read(Network*, unsigned char*, int, int);

/**
 * Writes data to the network.
 * @param network Pointer to the network object
 * @param buffer Pointer to the data buffer to write
 * @param len Length of the data to write
 * @param timeout_ms Timeout in milliseconds for the write operation
 * @return Number of bytes written on success, -1 on failure
 */
int write(Network*, unsigned char*, int, int);

/**
 * Disconnects the network connection.
 * @param network Pointer to the network object
 */
void disconnect(Network*);

/**
 * Initializes a network object.
 * @param network Pointer to the network object
 */
void NewNetwork(Network*);

/**
 * Establishes a network connection.
 * @param network Pointer to the network object
 * @param host Hostname or IP address of the MQTT broker
 * @param port Port number of the MQTT broker
 * @return 0 on success, -1 on failure
 */
int ConnectNetwork(Network*, char*, int);

#endif //RTOS_NETWORK_H