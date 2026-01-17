#include "Data_Generate.h"

void sighandler(int signo){
  if (signo == SIGINT){
    printf("client exiting.\n");
    exit(0);
  }
}

int main(int argc, char *argv[]) {
  setbuf(stdout, NULL);
  printf("client start PID:%d PPID:%d\n", getpid(), getppid());
  fflush(stdout);
  time_t program_start = time(NULL);
  signal(SIGINT, sighandler);
  char* IP = "149.89.40.100";
  int server_socket = client_tcp_handshake(IP);
  ///getting ip address 
   struct sockaddr_in local_addr;
     socklen_t addr_len = sizeof(local_addr);
       getsockname(server_socket, (struct sockaddr*)&local_addr, &addr_len);
         char my_ip[INET_ADDRSTRLEN];
           inet_ntop(AF_INET, &local_addr.sin_addr, my_ip, INET_ADDRSTRLEN);
  printf("Connected to server at %s\n", IP);
  int rbuffer[2];
  // receive initial data from server
  int rec = recv(server_socket, rbuffer, sizeof(rbuffer),MSG_WAITALL);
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
      long long n = recv(server_socket, data + bytesR, remain,MSG_WAITALL);
      if(n <= 0) {
        printf("Error receiving data from server\n");
        exit(0);
      }
        bytesR += n;
    }
    //printf("[CLIENT] loaded data from socket!!! num_points: %d, dims: %d\n", num_points, dims);
  

  /////////////////////////RUN REGRESSIOn///////////////////////////////
  fflush(stdout);
  double* weights = regressionFULL(shared, num_points, dims);
  printf("client reconnecting, PID:%d\n", getpid());
  fflush(stdout);
  //////////////////////reconnect w client and SEND BACK WEIGHTS FOR GLOBAL AGGREGATION///////////////////////////
  server_socket = client_tcp_handshake(IP);
  if(server_socket < 0){
    err_dg();
  }
  int sent = send(server_socket, weights, sizeof(double)*(dims + 1), 0);
  if(sent < sizeof(double)*(dims + 1)){
    err_dg();
  }
///getting ip address 
//   struct sockaddr_in local_addr;
//     socklen_t addr_len = sizeof(local_addr);
//       getsockname(server_socket, (struct sockaddr*)&local_addr, &addr_len);
//         char my_ip[INET_ADDRSTRLEN];
//           inet_ntop(AF_INET, &local_addr.sin_addr, my_ip, INET_ADDRSTRLEN);
          
  close(server_socket);
  shmdt(shared);
  shmctl(shmid, IPC_RMID, NULL);
  free(weights);
  


  time_t program_end = time(NULL);
  double total_time = difftime(program_end, program_start);

//   
//   printf("CLIENT %s finished. Time : %lf seconds\n", my_ip, total_time);
///////////////////////////////////////////////////////////////////////////////////////////////////


  //printf("[CLIENT] exiting... sent weights to server\n");
  exit(0);
  return 0;
}
