#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "socket.h"

// ------------------------------------------------------------------------------------------------
// Open socket to QEMU
// ------------------------------------------------------------------------------------------------
SOCKET open_socket(const char* host, int port) {
    SOCKET sockfd;
    struct sockaddr_in server;
    
    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sockfd == INVALID_SOCKET) {
        fprintf(stderr, "*** Error Socket creation failed. Error: %d\n", WSAGetLastError());
        return INVALID_SOCKET;
    }
    
    // Setup server address
    server.sin_family = AF_INET;
    server.sin_port = htons((u_short)port);
    server.sin_addr.s_addr = inet_addr(host);
    
    // Connect to QEMU
    if (connect(sockfd, (struct sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        fprintf(stderr, "*** Error Socket connection failed. Error: %d\n", WSAGetLastError());
        closesocket(sockfd);
        return INVALID_SOCKET;
    }
    
    // // Initialize GDB connection
    // if (gdb_init(sockfd) != 0) {
        // fprintf(stderr, "GDB init failed\n");
        // closesocket(sockfd);
        // return INVALID_SOCKET;
    // }
    
    return sockfd;
}

void close_socket(SOCKET sockfd) {
    if (sockfd != INVALID_SOCKET) {
        closesocket(sockfd);
    }
}


int recv_with_timeout(SOCKET sockfd, char* buf, int len, int timeout_ms) {
    fd_set read_fds;
    struct timeval timeout;
    
    FD_ZERO(&read_fds);
    FD_SET(sockfd, &read_fds);
    timeout.tv_sec = timeout_ms / 1000;
    timeout.tv_usec = (timeout_ms % 1000) * 1000;
    
    int select_result = select(0, &read_fds, NULL, NULL, &timeout);
    
    if (select_result <= 0) {
        if (select_result == 0) {
            mti_PrintFormatted("[Recv] Timeout after %d ms\n", timeout_ms);
        } else {
            mti_PrintFormatted("[Recv] select error: %d\n", WSAGetLastError());
        }
        return -1;
    }
    
    // Data is available, safe to recv()
    return recv(sockfd, buf, len, 0);
}



