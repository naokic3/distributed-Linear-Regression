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
  double** data = calloc(total_size, sizeof(double*));
  // receive data from server
  recv(server_socket, data, total_size, 0);
  printf("Received data from server\n");

  // run regression
  // send back gradients

  while(1) {
    // keep alive for now
  }

  return 0;
}
