#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string.h>

#define PORT 5000

typedef struct{
    int listen_fd; // file descriptor 

} server_t;

int server_listen(server_t* server){
    /*
        creates a socket for the server and makes it passive
        such that we can wait for connections on it later
    */

    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    
    /* sockaddr_in -> struct that stores the ipv4 address of a 
    socket, containing the:
    
    -> address family: sin_family
    -> port: sin_port 
    -> ip address: sin_addr 
    */
   
   if( socket_fd == -1 ){
       perror("socket");
       return 1;
    }

    struct sockaddr_in socket_address = {0};

    socket_address.sin_family = AF_INET;
    socket_address.sin_port = htons(PORT);
    socket_address.sin_addr.s_addr = htonl(INADDR_ANY);

    if(bind(socket_fd, (struct sockaddr *) &socket_address, sizeof(socket_address)) == -1){
        perror("bind");
        close(socket_fd);
        
        return 1;   
    }
    
    if( listen(socket_fd, 10) == -1 ){
        perror("listen");
        close(socket_fd);

        return 1;
    }

    server -> listen_fd = socket_fd;

    return 0;    
}

int server_accept(server_t * server){
    /*
        accepts new connections then prints 
        a greeting message to them
    */

    int client_fd = accept(server -> listen_fd, NULL, NULL);
    
    if(client_fd == -1){
        perror("accept");

        return 1;
    }
    char* message = (char *)malloc(sizeof(char) * 100);

    if( message == NULL ){
        perror("message var");
        
        return 1;
    }

    strcpy(message, "HELLO FROM THE OTHER SIIIIIIIIIDE\n");

    send(client_fd, (char *)message, sizeof(char) * strlen(message), 0);

    close(client_fd);
    free(message);

    return 0;
}

int main(){
    int err = 0;

    server_t server = {0};
    err = server_listen(&server);

    if(err){
        printf("FAILED to listen on address 0.0.0.0:%d PORT", PORT );
        return err;
    }

    for(;;){
        err = server_accept(&server);
        if(err){
            printf("FAILED accepting connection\n");
        }
    }

    return 0;
}