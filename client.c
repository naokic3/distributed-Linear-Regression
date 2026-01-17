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
  int rbuffer[2];
  // receive initial data from server
  recv(server_socket, rbuffer, sizeof(rbuffer), 0);
  int num_points = rbuffer[0];
  int dims = rbuffer[1];
  printf("Received num_points: %d, dims: %d from server\n", num_points, dims);
  long long total_size = num_points * (dims + 2) * sizeof(double);


  ///////////////////ALLOCATE SHARED MEMORY?///////////////////////////
    int rowSize = dims + 2; 
    long long total_size = num_points * rowSize * sizeof(double);
    int shmid = shmget(IPC_PRIVATE, total_size, IPC_CREAT | 0666);
    if(shmid < 0){
      err_dg();
    }
    double* shared = (double*)shmat(shmid, NULL, 0);
    if(shared == (double*)-1){
        err_dg();
    }
    printf("shared memory allocated! size: %lld bytes\n", total_size);

    for(int i=0; i<num_points; i++){
      recv(server_socket, &shared[i*rowSize], sizeof(double)*rowSize, 0);
    }
    printf("[CLIENT] loaded data from socket!!! num_points: %d, dims: %d\n", num_points, dims);


  /////////////////////////RUN REGRESSIOn///////////////////////////////
  double* weights = calloc(dims + 1, sizeof(double));
  double* weights = regresssionFULL(shared);
  //////////////////////SEND BACK WEIGHTS FOR GLOBAL AGGREGATION///////////////////////////
  send(server_socket, weights, sizeof(double)*(dims + 1), 0);
  close(server_socket);
  printf("[CLIENT] exiting... sent weights to server\n");
  exit(0);
  return 0;
}
