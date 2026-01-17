#include "Data_Generate.h"
//will be the main server for the distributed computing. Will also macro to ssh into other pcs.

void sighandler(int signo){
if (signo == SIGINT){
  printf("\nServer shutting down.\n");
  exit(0);
}
}

int main(int argc, char *argv[]) {
  ///GET INFO ON DATA GENERATION
  char* filename;
  int points,dims;
  if(argc == 4){
    points = atoi(argv[1]);
    dims = atoi(argv[2]);
    filename = argv[3];
  }else{
    printf("wrong input! Input filename, # data points, dimensions\n");
    exit(0);
  }
  generateData(filename, points, dims);






signal(SIGINT, sighandler);
int listen_socket = server_setup();
printf("Server is listening on port 9845...\n");

int num_workers = 30;
char *machine_prefix = "marge";
char* server_ip = "149.89.40.100"; 
for(int i = 1; i <= num_workers; i++){
  int f = fork();
  if(f == 0){ // child
    char remote_path[256];
    sprintf(remote_path, "149.89.40.%d", 100 + i); 
    printf("[Master] Launching worker on %s\n", remote_path);
    execlp("ssh", "ssh", remote_path, "./client", server_ip, NULL); //149.89.40.(100-134)
    perror("ssh failed");
    exit(1);
  }
}

char* filename = "data.txt";
FILE* file = fopen(filename, "r");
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
double** data = calloc(total_size, sizeof(double*)); 

for(int i=0; i<num_points; i++){
  data[i] = calloc(rowSize, sizeof(double));
  fread(data[i], sizeof(double), rowSize,file);
}
fclose(file);


int i = 0;
//SEND DATA LOOP
while(i < num_workers){
  int client_socket = server_tcp_handshake(listen_socket);
  printf("[Master] Connection accepted from %dth worker! iter 1 \n", i);

  int pid = fork();
  if(pid == 0) {
    long sizeDist = total_size / num_workers;
    double** dataSEND = data[sizeDist * i];

    ///////////////LOAD DATA INTO SOCKETS/////////////////////////
    send(client_socket, &sizeDist, sizeof(int), 0);
    send(client_socket, &dims, sizeof(int), 0);
    send(client_socket, dataSEND, strlen(dataSEND), 0); //might need to break up
    close(client_socket);
    i++;
  } else if(pid <0){
    printf("error with forking");
    close(client_socket);
    exit(0);
  }
}

i = 0;
while(i<num_workers){
  int client_socket = server_tcp_handshake(listen_socket);
  printf("[Master] Connection accepted from %dth worker! iter 2 \n", i);
  int pid = fork();
  if(pid == 0){
    // send dimensions/points to worker
    // receive gradient result
    double* weights = calloc(dims + 1, sizeof(double));
    recv(client_socket, weights, sizeof(double)*(dims + 1), 0);
    printf("[Master] Received weights from worker:\n");
    close(client_socket);
    exit(0);
} else if(pid <0){
  printf("error with forking");
  close(client_socket);
  exit(0);
  }
  close(client_socket);
}



    
}
