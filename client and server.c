#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

#pragma comment(lib,"ws2_32.lib")

#define PORT 12345

int main() {
    WSADATA wsa;           // Winsock data structure to store socket library info
    SOCKET s;              // Socket descriptor for client connection
    struct sockaddr_in server;  // Server address structure (IPv4)
    char buffer[1024];     // Buffer to store message sent/received
    int recv_size;         // Variable to store number of bytes received

    // Initialize Winsock library (version 2.2)
    printf("Initializing Winsock...\n");
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("Failed. Error Code: %d\n", WSAGetLastError());
        return 1;
    }

    // Create a TCP/IP socket (AF_INET for IPv4, SOCK_STREAM for TCP)
    s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET) {
        printf("Could not create socket: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    // Configure server address structure
    server.sin_family = AF_INET;                    // IPv4 address family
    server.sin_addr.s_addr = inet_addr("127.0.0.1"); // localhost IP address
    server.sin_port = htons(PORT);                 // Convert port to network byte order

    // Attempt to connect to the server
    if (connect(s, (struct sockaddr *)&server, sizeof(server)) < 0) {
        printf("Connection failed\n");
        closesocket(s);
        WSACleanup();
        return 1;
    }

    // Prompt user to enter a message
    printf("Enter message to send: ");
    fgets(buffer, sizeof(buffer), stdin);  // Read message from user input
    
    // Send the message to the server
    send(s, buffer, strlen(buffer), 0);

    // Receive the echoed message from the server
    recv_size = recv(s, buffer, 1024, 0);
    if (recv_size > 0) {
        buffer[recv_size] = '\0';  // Null-terminate the received string
        printf("Echoed from server: %s\n", buffer);
    }

    // Clean up: close socket and shutdown Winsock
    closesocket(s);
    WSACleanup();
    return 0;
}
