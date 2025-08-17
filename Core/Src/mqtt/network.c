/**
* @file    network.c
 * @brief   Network interface for MQTT communication in RTOS
 * @ingroup Network
 * @author  Wagner Luca, Rotter Niklas
 * @date    2025-08-17
 *
*/

#include "mqtt/network.h"
#include "wifi.h"
#include "SEGGER_SYSVIEW.h"
#include <string.h>

// Converts an IPv4 address string (e.g., "192.168.1.1") to a 4-byte array.
// Returns 0 on success, -1 if the format is invalid, -2 if any octet is out of range.
int string_to_ip4(const char *ip_str, uint8_t ip[4]) {
    int a, b, c, d;

    // Parse the string and extract four integer values separated by dots
    if (sscanf(ip_str, "%d.%d.%d.%d", &a, &b, &c, &d) != 4) {
        return -1; // Invalid format
    }

    // Check if any value is outside the valid range for an IPv4 octet (0-255)
    if ((a | b | c | d) & ~0xFF) {
        return -2; // Out of range
    }

    // Assign the parsed values to the output array as 8-bit unsigned integers
    ip[0] = (uint8_t)a;
    ip[1] = (uint8_t)b;
    ip[2] = (uint8_t)c;
    ip[3] = (uint8_t)d;

    return 0; // Success
}

unsigned long MilliTimer;

char TimerIsExpired(Timer* timer) {
	// Check if the timer has expired by comparing the current time with the end time
	long left = timer->end_time - MilliTimer;
	return (left < 0);
}


void TimerCountdownMS(Timer* timer, unsigned int timeout) {
	// Set the end time of the timer to the current time plus the specified timeout in milliseconds
	timer->end_time = MilliTimer + timeout;
}


void TimerCountdown(Timer* timer, unsigned int timeout) {
	// Set the end time of the timer to the current time plus the specified timeout in seconds
	timer->end_time = MilliTimer + (timeout * 1000);
}


int TimerLeftMS(Timer* timer) {
	// Calculate the remaining time in milliseconds until the timer expires
	long left = timer->end_time - MilliTimer;
	return (left < 0) ? 0 : left;
}


void TimerInit(Timer* timer) {
	// Initialize the timer by setting its end time to 0
	timer->end_time = 0;
}



int read(Network* n, unsigned char* buffer, int len, int timeout_ms) {
	// Receive data from the network socket with a specified timeout
	uint16_t rcvlen;
	if (WIFI_ReceiveData(n->my_socket, buffer, len, &rcvlen, timeout_ms) == WIFI_STATUS_OK)
	{
		return rcvlen;
	}
	return -1;
}


int write(Network* n, unsigned char* buffer, int len, int timeout_ms) {
	// Send data over the network socket with a specified timeout
	uint16_t sendLen;
	if (WIFI_SendData(n->my_socket, buffer, len, &sendLen, timeout_ms) == WIFI_STATUS_OK)
	{
		return sendLen;
	}
	return -1;
}


void disconnect(Network* n) {
	// Close the network connection associated with the socket
	WIFI_CloseClientConnection(n->my_socket);
}


void NewNetwork(Network* n) {
	// Initialize a new network structure
	n->my_socket = 0;
	n->mqttread = read;
	n->mqttwrite = write;
	n->disconnect = disconnect;
}

int ConnectNetwork(Network* n, char* addr, int port)
{
	// Convert the address string to an IPv4 address
	const uint8_t broker_ip[] = {0, 0, 0, 0};
	if (string_to_ip4(addr, (uint8_t *)broker_ip) != 0) {
		return -1;
	}
	// Initialize the network connection
	if (WIFI_OpenClientConnection(n->my_socket, WIFI_TCP_PROTOCOL, "test",broker_ip, port, 0) == WIFI_STATUS_OK)
	{
		return 0;
	}
	return -1;

}

