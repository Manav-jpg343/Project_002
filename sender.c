
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

struct Track {
    int track_id;
    int hour, min, sec;
    float millisec;
    float x, y, z;
};

int main() {
    int sock;
    struct sockaddr_in server;
    struct Track t;
    char buffer[1024];

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    memset(&server, 0, sizeof(server));

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    while (1) {
        printf("\nEnter Track ID (-1 to exit): ");
        scanf("%d", &t.track_id);

        if (t.track_id == -1) {
            strcpy(buffer, "END");

            sendto(sock, buffer, strlen(buffer), 0,
                   (struct sockaddr *)&server, sizeof(server));

            break;
        }

        printf("Enter Hour: ");
        scanf("%d", &t.hour);

        printf("Enter Minute: ");
        scanf("%d", &t.min);

        printf("Enter Second: ");
        scanf("%d", &t.sec);

        printf("Enter Milliseconds: ");
        scanf("%f", &t.millisec);

        printf("Enter X: ");
        scanf("%f", &t.x);

        printf("Enter Y: ");
        scanf("%f", &t.y);

        printf("Enter Z: ");
        scanf("%f", &t.z);

        snprintf(buffer, sizeof(buffer),
                 "Track ID: %d\n"
                 "Time: %02d:%02d:%02d\n"
                 "Milliseconds: %.2f\n"
                 "X: %.2f\n"
                 "Y: %.2f\n"
                 "Z: %.2f\n",
                 t.track_id, t.hour, t.min, t.sec,
                 t.millisec, t.x, t.y, t.z);

        sendto(sock, buffer, strlen(buffer), 0,
               (struct sockaddr *)&server, sizeof(server));

        printf("\nTrack data sent successfully!\n");
    }

    close(sock);
    return 0;
}
