#ifndef SOCKET_H
#define SOCKET_H

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#include <mti.h>

//---------------------------------------------------------------------------
// Prototypes
//---------------------------------------------------------------------------
SOCKET open_socket(const char* host, int port);
void close_socket(SOCKET sockfd);
int recv_with_timeout(SOCKET sockfd, char* buf, int len, int timeout_ms);

#endif // SOCKET_H