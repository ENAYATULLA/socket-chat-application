#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int clientSocket;
    struct sockaddr_in serverAddr;
    char buffer[1024];

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(clientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    while (1) {
        printf("You: ");
        fgets(buffer, sizeof(buffer), stdin);

        send(clientSocket, buffer, strlen(buffer), 0);

        recv(clientSocket, buffer, sizeof(buffer), 0);
        printf("Server: %s\n", buffer);
    }

    return 0;
}
