//
// Created by Niklas Rotter on 13.08.25.
//

#ifndef RTOS_NETWORK_H
#define RTOS_NETWORK_H
#include <stdint.h>

typedef struct Timer Timer;

struct Timer {
    unsigned long systick_period;
    unsigned long end_time;
};

void TimerInit(Timer *T);
char TimerIsExpired(Timer *T);
void TimerCountdownMS(Timer *T, unsigned int timeout);
void TimerCountdown(Timer *T, unsigned int timeout);
int TimerLeftMS(Timer *T);


typedef struct Network Network;

struct Network
{
    int my_socket;
    int (*mqttread) (Network*, unsigned char*, int, int);
    int (*mqttwrite) (Network*, unsigned char*, int, int);
    void (*disconnect) (Network*);
};

int read(Network*, unsigned char*, int, int);
int write(Network*, unsigned char*, int, int);
void disconnect(Network*);
void NewNetwork(Network*);
int ConnectNetwork(Network*, char*, int);

// int TLSConnectNetwork(Network*, char*, int, SlSockSecureFiles_t*, unsigned char, unsigned int, char);

#endif //RTOS_NETWORK_H