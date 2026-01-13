#include "Data_Generate.h"
void sighandler(int signo){
    if (signo == SIGINT){
        printf("client exiting.\n");
        //remove(WKP);
        exit(0);
    }

}

void sighandler(int signo){
    if (signo == SIGINT){
        printf("client exiting.\n");
        exit(0);
    }
}

int main(int argc, char *argv[]) {
    signal(SIGINT, sighandler);
    if (argc < 2) {
        printf("Usage: ./client <server_ip>\n");
        exit(1);
    }
    int server_socket = client_tcp_handshake(argv[1]);
    printf("Connected to server at %s\n", argv[1]);

    // receive data from server
    // run regression
    // send back gradients

    while(1) {
        // Keep alive for now
    }

    return 0;
}
