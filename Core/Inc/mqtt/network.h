//
// Created by Niklas Rotter on 13.08.25.
//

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