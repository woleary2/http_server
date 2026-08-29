#include <stdlib.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
        int fd = socket(AF_INET, SOCK_STREAM, 0);

        while(1) {
                printf("Waiting for request\n");
                sleep(1);
        }
}