#ifndef Data_Generate_H
#define Data_Generate_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <math.h>
#include <errno.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <sys/shm.h>
#include <sys/ipc.h>
#include <sys/wait.h>
#include <netinet/tcp.h>
#ifndef PI
#define PI 3.14159265358979323846
#define NUMBER_PROCESSES 10
#endif

//networking.c
int server_setup();
int server_tcp_handshake(int listen_socket);
int client_tcp_handshake(char * server_address);
void err(int i, char* message);

//Data_Generate.c
void err_dg(); // Renamed to avoid conflict with networking err
double randomDouble(double min, double max);
double NormalDSampler(int std, int mean);
void saveData(char* filename, int points, int dims, double* data);

//algorithm.c
double equation(double* weights, double* data_row, int dims);
double loss(double* weights, double* data_row, int dims);
double gradient(double* weights, double** data, int dims, int points, double learningRate);
double* regress(double* weights, double** data, int dims, int points, double learningRate);
void average(char* filename, int dims);

//process.c
void trainWorker(int id, double** data, int points, int dims, int pipefd);
double* regressionFULL(double* shared, int num_points, int dims);

//generate.c
int data_generate(int points,int dims);


#endif
