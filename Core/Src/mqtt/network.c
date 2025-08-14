#include "mqtt/network.h"
#include "wifi.h"
#include "SEGGER_SYSVIEW.h"
#include <string.h>

int string_to_ip4(const char *ip_str, uint8_t ip[4]) {
	int a, b, c, d;

	if (sscanf(ip_str, "%d.%d.%d.%d", &a, &b, &c, &d) != 4) {
		return -1; // Formatfehler
	}

	// Wertebereich prüfen (0–255)
	if ((a | b | c | d) & ~0xFF) {
		return -2; // Ungültiger wert
	}

	ip[0] = (uint8_t)a;
	ip[1] = (uint8_t)b;
	ip[2] = (uint8_t)c;
	ip[3] = (uint8_t)d;

	return 0;
}

void TimerInit(Timer *T) {
	T->xTicksToWait = 0;
	T->xTicksStartTime = 0;
}

char TimerIsExpired(Timer *T) {
	uint32_t now = HAL_GetTick();
	uint32_t elapsed = now - T->xTicksStartTime;
	return (elapsed >= T->xTicksToWait) ? 1 : 0;
}

void TimerCountdownMS(Timer *T, unsigned int timeout) {
	T->xTicksToWait = timeout;
	T->xTicksStartTime = HAL_GetTick();
}

void TimerCountdown(Timer *T, unsigned int timeout) {
	TimerCountdownMS(T, timeout * 1000);
}

int TimerLeftMS(Timer *T) {
	uint32_t now = HAL_GetTick();
	uint32_t elapsed = now - T->xTicksStartTime;
	return (elapsed >= T->xTicksToWait) ? 0 : (int)(T->xTicksToWait - elapsed);
}


int read(Network* n, unsigned char* buffer, int len, int timeout_ms) {
	// SlTimeval_t timeVal;
	// SlFdSet_t fdset;
	// int rc = 0;
	// int recvLen = 0;
	//
	// SL_FD_ZERO(&fdset);
	// SL_FD_SET(n->my_socket, &fdset);
	//
	// timeVal.tv_sec = 0;
	// timeVal.tv_usec = timeout_ms * 1000;
	// if (sl_Select(n->my_socket + 1, &fdset, NULL, NULL, &timeVal) == 1) {
	// 	do {
	// 		rc = sl_Recv(n->my_socket, buffer + recvLen, len - recvLen, 0);
	// 		recvLen += rc;
	// 	} while(recvLen < len);
	// }
	// return recvLen;

	uint16_t rcvlen;
	if (WIFI_ReceiveData(n->my_socket, buffer, len, &rcvlen, timeout_ms) == WIFI_STATUS_OK)
	{
		return rcvlen; // Anzahl der empfangenen Bytes zurückgeben
	}
	return -1; // Fehler beim Empfang
}


int write(Network* n, unsigned char* buffer, int len, int timeout_ms) {
	// SlTimeval_t timeVal;
	// SlFdSet_t fdset;
	// int rc = 0;
	// int readySock;
	//
	// SL_FD_ZERO(&fdset);
	// SL_FD_SET(n->my_socket, &fdset);
	//
	// timeVal.tv_sec = 0;
	// timeVal.tv_usec = timeout_ms * 1000;
	// do {
	// 	readySock = sl_Select(n->my_socket + 1, NULL, &fdset, NULL, &timeVal);
	// } while(readySock != 1);
	// rc = sl_Send(n->my_socket, buffer, len, 0);
	// return rc;

	uint16_t sendLen;
	if (WIFI_SendData(n->my_socket, buffer, len, &sendLen, timeout_ms) == WIFI_STATUS_OK)
	{
		return sendLen; // Anzahl der gesendeten Bytes zurückgeben
	}
	return -1; // Fehler beim Senden
}


void disconnect(Network* n) {
	WIFI_CloseClientConnection(n->my_socket);
}


void NewNetwork(Network* n) {
	n->my_socket = 0;
	n->mqttread = read;
	n->mqttwrite = write;
	n->disconnect = disconnect;
}

int ConnectNetwork(Network* n, char* addr, int port)
{
	// SlSockAddrIn_t sAddr;
	// int addrSize;
	// int retVal;
	// unsigned long ipAddress;
	//
	// sl_NetAppDnsGetHostByName(addr, strlen(addr), &ipAddress, AF_INET);
	//
	// sAddr.sin_family = AF_INET;
	// sAddr.sin_port = sl_Htons((unsigned short)port);
	// sAddr.sin_addr.s_addr = sl_Htonl(ipAddress);
	//
	// addrSize = sizeof(SlSockAddrIn_t);
	//
	// n->my_socket = sl_Socket(SL_AF_INET,SL_SOCK_STREAM, 0);
	// if( n->my_socket < 0 ) {
	// 	// error
	// 	return -1;
	// }
	//
	// retVal = sl_Connect(n->my_socket, ( SlSockAddr_t *)&sAddr, addrSize);
	// if( retVal < 0 ) {
	// 	// error
	// 	sl_Close(n->my_socket);
	//     return retVal;
	// }
	//
	// SysTickIntRegister(SysTickIntHandler);
	// SysTickPeriodSet(80000);
	// SysTickEnable();
	//
	// return retVal;
	const uint8_t broker_ip[] = {0, 0, 0, 0}; // Platzhalter für die IP-Adresse
	if (string_to_ip4(addr, (uint8_t *)broker_ip) != 0) {
		return -1; // Ungültige IP-Adresse
	}
	if (WIFI_OpenClientConnection(n->my_socket, WIFI_TCP_PROTOCOL, "test",broker_ip, port, 0) == WIFI_STATUS_OK)
	{
		// Socket erfolgreich geöffnet, nutze n->my_socket weiter zum Schreiben/Lesen
		return 0; // Erfolgreich verbunden
	}
	return -1; // Fehler beim Öffnen der Verbindung

}


// int TLSConnectNetwork(Network *n, char* addr, int port, SlSockSecureFiles_t* certificates, unsigned char sec_method, unsigned int cipher, char server_verify) {
// 	SlSockAddrIn_t sAddr;
// 	int addrSize;
// 	int retVal;
// 	unsigned long ipAddress;
//
// 	retVal = sl_NetAppDnsGetHostByName(addr, strlen(addr), &ipAddress, AF_INET);
// 	if (retVal < 0) {
// 		return -1;
// 	}
//
// 	sAddr.sin_family = AF_INET;
// 	sAddr.sin_port = sl_Htons((unsigned short)port);
// 	sAddr.sin_addr.s_addr = sl_Htonl(ipAddress);
//
// 	addrSize = sizeof(SlSockAddrIn_t);
//
// 	n->my_socket = sl_Socket(SL_AF_INET,SL_SOCK_STREAM, SL_SEC_SOCKET);
// 	if (n->my_socket < 0) {
// 		return -1;
// 	}
//
// 	SlSockSecureMethod method;
// 	method.secureMethod = sec_method;
// 	retVal = sl_SetSockOpt(n->my_socket, SL_SOL_SOCKET, SL_SO_SECMETHOD, &method, sizeof(method));
// 	if (retVal < 0) {
// 		return retVal;
// 	}
//
// 	SlSockSecureMask mask;
// 	mask.secureMask = cipher;
// 	retVal = sl_SetSockOpt(n->my_socket, SL_SOL_SOCKET, SL_SO_SECURE_MASK, &mask, sizeof(mask));
// 	if (retVal < 0) {
// 		return retVal;
// 	}
//
// 	if (certificates != NULL) {
// 		retVal = sl_SetSockOpt(n->my_socket, SL_SOL_SOCKET, SL_SO_SECURE_FILES, certificates->secureFiles, sizeof(SlSockSecureFiles_t));
// 		if(retVal < 0)
// 		{
// 			return retVal;
// 		}
// 	}
//
// 	retVal = sl_Connect(n->my_socket, ( SlSockAddr_t *)&sAddr, addrSize);
// 	if( retVal < 0 ) {
// 		if (server_verify || retVal != -453) {
// 			sl_Close(n->my_socket);
// 			return retVal;
// 		}
// 	}
//
// 	SysTickIntRegister(SysTickIntHandler);
// 	SysTickPeriodSet(80000);
// 	SysTickEnable();
//
// 	return retVal;
// }
//

