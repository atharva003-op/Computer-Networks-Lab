#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main()
{
    int sockfd;
    char buffer[1024];
    struct sockaddr_in server_addr;
    socklen_t len = sizeof(server_addr);

    // Create UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0)
    {
        perror("Socket creation failed");
        exit(1);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Send initial message to server
    strcpy(buffer, "Hello Server");
    sendto(sockfd, buffer, strlen(buffer), 0,
           (struct sockaddr *)&server_addr, len);

    printf("Waiting for messages from server...\n");

    while (1)
    {
        int n = recvfrom(sockfd, buffer, sizeof(buffer) - 1,
                         0, NULL, NULL);

        if (n < 0)
        {
            perror("Receive failed");
            break;
        }

        buffer[n] = '\0';

        printf("Message from Server: %s", buffer);

        if (strncmp(buffer, "exit", 4) == 0)
            break;
    }

    close(sockfd);
    return 0;
}
