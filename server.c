#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddr;
    char buffer[1024];

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));

    listen(serverSocket, 1);

    printf("Waiting for client...\n");

    clientSocket = accept(serverSocket, NULL, NULL);

    printf("Client connected.\n");

    while (1) {
        recv(clientSocket, buffer, sizeof(buffer), 0);
        printf("Client: %s\n", buffer);

        printf("You: ");
        fgets(buffer, sizeof(buffer), stdin);

        send(clientSocket, buffer, strlen(buffer), 0);
    }

    return 0;
}
