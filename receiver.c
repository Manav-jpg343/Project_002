
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
    int sock;
    struct sockaddr_in server, client;
    char buffer[1024];
    socklen_t len = sizeof(client);
    int n;

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    memset(&server, 0, sizeof(server));

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (bind(sock, (struct sockaddr *)&server,
             sizeof(server)) < 0) {
        perror("Bind failed");
        close(sock);
        return 1;
    }

    printf("UDP Receiver waiting for data...\n");

    while (1) {
        memset(buffer, 0, sizeof(buffer));

        n = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                     (struct sockaddr *)&client, &len);

        if (n < 0) {
            perror("Receive failed");
            continue;
        }

        buffer[n] = '\0';

        if (strcmp(buffer, "END") == 0) {
            printf("\nSender disconnected.\n");
            break;
        }

        printf("\nReceived Track Data:\n");
        printf("%s", buffer);
        printf("-------------------------\n");
    }

    close(sock);
    return 0;
}
