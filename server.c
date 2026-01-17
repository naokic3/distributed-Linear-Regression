#include "Data_Generate.h"
#define maxsocketbuffer 212992
//will be the main server for the distributed computing. Will also macro to ssh into other pcs.

void sighandler(int signo){
if (signo == SIGINT){
  printf("\nServer shutting down.\n");
  exit(0);
}
}

int main(int argc, char *argv[]) {
  
  ///GET INFO ON DATA GENERATION
  char* filename = "data.txt";
  time_t program_start = time(NULL);
  signal(SIGINT, sighandler);
  int listen_socket = server_setup();
  printf("Server is listening on port 9848...\n");
  time_t ssh_start = time(NULL);
  int num_workers = 20;
  char *machine_prefix = "marge";
  char* server_ip = "149.89.40.100"; 
  for(int i = 1; i <= num_workers; i++){
    int f = fork();
    if(f == 0){ // child
      char remote_path[256];
      char cmd[512];
      char cwd[256];
      if(i != 17 && i != 8){
      getcwd(cwd, sizeof(cwd));
      sprintf(cmd, "cd %s && ./client %s", cwd, server_ip);
      sprintf(remote_path, "149.89.40.%d", 100 + i); 
      printf("[Master] Launching worker on %s\n", remote_path);
      execlp("ssh", "ssh", remote_path, cmd, NULL); //149.89.40.(100-134)
      perror("ssh failed");
      exit(1);
      } else if (i == 8){
        getcwd(cwd, sizeof(cwd));
      sprintf(cmd, "cd %s && ./client %s", cwd, server_ip);
      sprintf(remote_path, "149.89.40.%d", 100 + num_workers+1); 
      printf("[Master] Launching worker on %s\n", remote_path);
      execlp("ssh", "ssh", remote_path, cmd, NULL); //149.89.40.(100-134)
      perror("ssh failed");
      exit(1);
      } else{
          getcwd(cwd, sizeof(cwd));
        sprintf(cmd, "cd %s && ./client %s", cwd, server_ip);
        sprintf(remote_path, "149.89.40.%d", 100 + num_workers+2); 
        printf("[Master] Launching worker on %s\n", remote_path);
        execlp("ssh", "ssh", remote_path, cmd, NULL); //149.89.40.(100-134)
        perror("ssh failed");
        exit(1);
                                              
          
          
          }
      
    }
  }
  time_t ssh_end = time(NULL);

  time_t send_data_start = time(NULL);
  FILE* file = fopen(filename, "rb");
  if(!file){
    perror("Cannot open file");
    exit(1);
  }

  //READING FROM FILE DATA////////////////////////////////////
  int num_points, dims;
  fread(&num_points, sizeof(int), 1, file);
  fread(&dims, sizeof(int), 1, file);

  int rowSize = dims + 2; 
  long long total_size = num_points * rowSize * sizeof(double);
  double* data = malloc(total_size); 
  fread(data, sizeof(double), num_points * rowSize, file);
  fclose(file);

  int pointsworker = num_points / num_workers;
  
  int remainder = num_points % num_workers;
  int client_sockets[num_workers];
for(int i=0;i<num_workers;i++){
    client_sockets[i] = server_tcp_handshake(listen_socket);
}
  //SEND DATA LOOP
  for(int i = 0; i < num_workers; i++){
    int client_socket = client_sockets[i];

    printf("[Master] Connection accepted from %dth worker! iter 1 \n", i+1);
    int pid = fork();
    if(pid == 0) {
      int workerP;
      if(i < remainder){
        workerP = pointsworker + 1;
      }else{
        workerP = pointsworker;
      }
      int start;
      if(i < remainder){
        start = i * (pointsworker + 1);
      }else{
        start = i * pointsworker + remainder;
      }
      long long offset = start * rowSize * sizeof(double);
      long long total_sizeworker = workerP * rowSize * sizeof(double);

      //send points/dims to worker
      int sent = send(client_socket, &workerP, sizeof(int), 0);
      sent += send(client_socket, &dims, sizeof(int), 0);
      if(sent != sizeof(int) * 2){
        printf("ERROR line 83 server.c");
      }
      ///////////////send data through chunks/////////////////////////
      long long bytes = 0;
      char* dataP = (char*) data + offset;

      while(bytes < total_sizeworker){
        long long sendTo;
        if(total_sizeworker - bytes > maxsocketbuffer){
          sendTo = maxsocketbuffer;
        }else{
          sendTo = total_sizeworker - bytes;
        }
        int sent = send(client_socket, dataP + bytes, sendTo, 0);
        if(sent == 0){
          printf("ERROR line 98 server.c");
        }
          bytes += sent;
        }
      close(client_socket);
      exit(0);
    }
  }
  for(int i = 0; i < num_workers; i++){
    close(client_sockets[i]);
}
  printf("[Master] Waiting for data sends to finish\n");
    for(int i = 0; i < num_workers; i++){
      wait(NULL);
    }
    time_t send_data_end = time(NULL);


  time_t compute_start = time(NULL);
  printf("\n DONE !!! \n [Master] Waiting for results from workers!!!\n");
  double* weightsfinal = calloc(dims + 1, sizeof(double));

int weight_pipes[num_workers][2];
for(int i=0; i < num_workers; i++){
  if(pipe(weight_pipes[i]) == -1){
    err_dg();
  }
}


  for(int i=0;i<num_workers;i++){
    int client_socket = server_tcp_handshake(listen_socket);
    printf("[Master] Connection accepted from %dth worker! iter 2 \n", i+1);
    int pid = fork();
    if(pid == 0){

      // send dimensions/points to worker
      // receive gradient result
      double* weights = calloc(dims + 1, sizeof(double));
      recv(client_socket, weights, sizeof(double)*(dims + 1), MSG_WAITALL);
      write(weight_pipes[i][1], weights, sizeof(double)*(dims + 1));
      close(weight_pipes[i][1]);
      
      free(weights);
      close(client_socket);
      exit(0);
  } else if(pid <0){
    printf("error with forking server.c");
    close(client_socket);
    exit(0);
    } else{
      close(client_socket);
    }
  } 
  

  printf("[Master] Waiting for all workers to complete\n");
  for (int i = 0; i < num_workers; i++) {
    wait(NULL);
  }
  time_t compute_end = time(NULL);
  sleep(0.2);
    for(int i = 0; i < num_workers; i++){
    double* weights = calloc(dims + 1, sizeof(double));
    read(weight_pipes[i][0], weights, sizeof(double)*(dims + 1));
//     printf("[Master] Received weights from worker %d:\n", i);
     for(int x = 0; x <= dims; x++) {
//         printf("  w[%d] = %f\n", x, weights[x]);
         weightsfinal[x] += weights[x];
     }
     
    free(weights);
    close(weight_pipes[i][0]);
}
  for(int x = 0; x <= dims; x++) {
    weightsfinal[x] /= (double)num_workers;
  }
  printf("[Master] Final averaged weights:\n");
  for(int x = 0; x <= dims; x++) {
    printf("  w[%d] = %f\n", x, weightsfinal[x]);
  }
  free(weightsfinal);
  printf("[Master] All workers completed. \n");


  time_t program_end = time(NULL);
  double total_time = difftime(program_end, program_start);
  double ssh_time = difftime(ssh_end, ssh_start);
  double send_data_time = difftime(send_data_end, send_data_start);
  double compute_time = difftime(compute_end, compute_start);
  printf("[Master] SSH setup time: %lf seconds\n", ssh_time);
  printf("[Master] Data sending time: %lf seconds\n", send_data_time);
  printf("[Master] Computation time: %lf seconds\n", compute_time);
  printf("[Master] Total time: %lf seconds\n", total_time);
  free(data);
  close(listen_socket);
  return 0;   
}
