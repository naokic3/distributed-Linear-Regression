#include "Data_Generate.h"

void sighandler(int signo){
  if (signo == SIGINT){
    printf("client exiting.\n");
    exit(0);
  }
}

int main(int argc, char *argv[]) {
  signal(SIGINT, sighandler);
  char* IP = "149.89.40.100";
  int server_socket = client_tcp_handshake(IP);
  printf("Connected to server at %s\n", IP);
  int rbuffer[2];
  // receive initial data from server
  int rec = recv(server_socket, rbuffer, sizeof(rbuffer), 0,MSG_WAITALL);
  if(rec < sizeof(rbuffer)){
    printf("ERROR line 19 client.c");
    exit(0);
  }
  int num_points = rbuffer[0];
  int dims = rbuffer[1];
  //printf("Received num_points: %d, dims: %d from server\n", num_points, dims);

  ///////////////////ALLOCATE SHARED MEMORY///////////////////////////
    int rowSize = dims + 2; 
    long long total_size = num_points * rowSize * sizeof(double);
    int shmid = shmget(IPC_PRIVATE, total_size, IPC_CREAT | 0666);
    if(shmid < 0){
      printf("ERROR line 30 client.c");
    }
    double* shared = (double*)shmat(shmid, NULL, 0);
    if(shared == (double*)-1){
        printf("ERROR line 34 client.c");
    }
    //printf("shared memory allocated! size: %lld bytes\n", total_size);

    long long bytesR = 0;
    char* data = (char*)shared;
    while (bytesR < total_size) {
      long long remain = total_size - bytesR;
      long long n = recv(server_socket, data + bytesR, remain, 0,MSG_WAITALL);
      if(n <= 0) {
        printf("Error receiving data from server\n");
        exit(0);
      }
        bytesR += n;
    }
    //printf("[CLIENT] loaded data from socket!!! num_points: %d, dims: %d\n", num_points, dims);
  

  /////////////////////////RUN REGRESSIOn///////////////////////////////
  double* weights = regressionFULL(shared, num_points, dims);
  //////////////////////reconnect w client and SEND BACK WEIGHTS FOR GLOBAL AGGREGATION///////////////////////////
  server_socket = client_tcp_handshake(IP);
  if(server_socket < 0){
    err_dg();
  }
  int sent = send(server_socket, weights, sizeof(double)*(dims + 1), 0);
  if(sent < sizeof(double)*(dims + 1)){
    err_dg();
  }
  close(server_socket);
  shmdt(shared);
  shmctl(shmid, IPC_RMID, NULL);
  free(weights);
  //printf("[CLIENT] exiting... sent weights to server\n");
  exit(0);
  return 0;
}
