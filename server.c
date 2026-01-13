#include "Data_Generate.h"
//will be the main server for the distributed computing. Will also macro to ssh into other pcs.
void sighandler(int signo){
    if (signo == SIGINT){
        printf("\nServer shutting down.\n");
        exit(0);
    }
}

int main(int argc, char *argv[]) {
    signal(SIGINT, sighandler);
    int listen_socket = server_setup();
    printf("Server is listening on port 9845...\n");

    int num_workers = 20;
    char *machine_prefix = "marge"
    
    for (int i = 0; i < num_workers; i++) {
        int f = fork();
        if (f == 0) { // child
            char remote_path[256] = "tgereltod60@marge.stuy.edu";
            printf("[Master] Launching worker on %s\n", remote_path);
            execlp("ssh", "ssh", remote_path, "./client", "127.0.0.1", NULL); //149.89.40.(100-134)

            perror("ssh failed");
            exit(1);
        }
    }

    while(1) {
        int client_socket = server_tcp_handshake(listen_socket);
        printf("[Master] Connection accepted from a worker!\n");
        
        if (fork() == 0) {

            // send dimensions/points to worker
            // receive gradient result
            close(client_socket);
            exit(0);
        }
        close(client_socket);
    }
    
    return 0;
}
#include "Data_Generate.h"
//will be the main server for the distributed computing. Will also macro to ssh into other pcs.
void sighandler(int signo){
    if (signo == SIGINT){
        printf("\nServer shutting down.\n");
        exit(0);
    }
}

int main(int argc, char *argv[]) {
    signal(SIGINT, sighandler);
    int listen_socket = server_setup();
    printf("Server is listening on port 9845...\n");

    int num_workers = 20;
    char *machine_prefix = "marge"
    
    for (int i = 0; i < num_workers; i++) {
        int f = fork();
        if (f == 0) { // child
            char remote_path[256] = "tgereltod60@marge.stuy.edu";
            printf("[Master] Launching worker on %s\n", remote_path); // range for computers is 149.89.40.100 - 149.89.40.134
            execlp("ssh", "ssh", remote_path, "./client", "149.89.40.100", NULL); //or 127.0.0.1

            perror("ssh failed");
            exit(1);
        }
    }

    while(1) {
        int client_socket = server_tcp_handshake(listen_socket);
        printf("[Master] Connection accepted from a worker!\n");
        
        if (fork() == 0) {

            // send dimensions/points to worker
            // receive gradient result
            close(client_socket);
            exit(0);
        }
        close(client_socket);
    }
    
    return 0;
}
