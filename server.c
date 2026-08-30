#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>
#include <string.h>

#define PORT "8080"

#define BUFFER_LEN 1024

int client_handler(int client_sock) {
        FILE *resp = fopen("index.html", "r");
        char index_page[2048];
        char buffer[BUFFER_LEN] = {0};

        if (resp != NULL) {
                size_t index_len = fread(index_page, sizeof(char), sizeof(index_page) - 1, resp);
                index_page[index_len] = '\0';
        } else {
                printf("Error opening file\n");
                exit(EXIT_FAILURE);
        }

        char http_response[4096] = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n";

        strcat(http_response, index_page);
        
        fclose(resp);

        struct sockaddr_storage client_addr;
        socklen_t client_addr_len = sizeof(client_addr);

        while(1) {
                printf("Waiting for request\n");
                
                int clientfd = accept(client_sock, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr_len);

                read(clientfd, buffer, BUFFER_LEN);
                printf("Read request: %s", buffer);

                write(clientfd, http_response, strlen(http_response));

                close(clientfd);
                memset(buffer, 0, BUFFER_LEN);

                sleep(1);
        }
}

int main(int argc, char *argv[]) {
        struct addrinfo hints, *res;

        memset(&hints, 0, sizeof(hints));
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;
        hints.ai_flags = AI_PASSIVE;

        getaddrinfo(NULL, PORT, &hints, &res);

        int sockfd = socket(res->ai_family, res->ai_socktype, res->ai_flags);

        if (sockfd < 0) {
                printf("Error creating socket\n");
                exit(EXIT_FAILURE);
        }

        int socketbind = bind(sockfd, res->ai_addr, res->ai_addrlen);

        if (socketbind < 0) {
                printf("Error binding to socket\n");
                exit(EXIT_FAILURE);
        }

        int list = listen(sockfd, 10);
        if (listen < 0) {
                printf("Listen failed\n");
                close(sockfd);
                exit(EXIT_FAILURE);
        }

        client_handler(sockfd);

}