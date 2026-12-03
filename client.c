#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 5000

typedef struct{
    int client_fd;
}client_t;

int client_connect(client_t* client){
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    if(socket_fd == -1){
        perror("client_socket_fd");
        return 1;
    }

    
}

int main(){
    return 0;
}