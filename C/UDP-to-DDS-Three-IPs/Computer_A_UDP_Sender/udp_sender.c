#include <arpa/inet.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define UDP_PORT 5000
#define BUFFER_SIZE 256

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <GATEWAY_IP>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in gateway_addr;
    memset(&gateway_addr, 0, sizeof(gateway_addr));
    gateway_addr.sin_family = AF_INET;
    gateway_addr.sin_port = htons(UDP_PORT);

    if (inet_pton(AF_INET, argv[1], &gateway_addr.sin_addr) != 1) {
        fprintf(stderr, "Invalid gateway IPv4 address: %s\n", argv[1]);
        close(sock);
        return 1;
    }

    printf("UDP sender started. Sending to %s:%d\n", argv[1], UDP_PORT);
    printf("Enter: radar_id,latitude,longitude,altitude,speed\n");
    printf("Example: 101,28.6139,77.2090,1500.5,450\n");
    printf("Type /quit to exit.\n\n> ");
    fflush(stdout);

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';

        if (strcmp(buffer, "/quit") == 0)
            break;

        if (buffer[0] == '\0') {
            printf("> ");
            fflush(stdout);
            continue;
        }

        ssize_t sent = sendto(sock, buffer, strlen(buffer), 0,
                              (struct sockaddr *)&gateway_addr,
                              sizeof(gateway_addr));
        if (sent < 0)
            perror("sendto");
        else
            printf("UDP packet sent (%zd bytes)\n", sent);

        printf("> ");
        fflush(stdout);
    }

    close(sock);
    return 0;
}
