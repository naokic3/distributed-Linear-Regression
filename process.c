#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>
#include <math.h>
#include <string.h>
#define NUM_PROCESSES 8

int main(int argc, char *argv[]){
    // call data generate. KNow where data is.

    int pipes[NUM_PROCESSES][2];

    for(int i=0;i<NUM_PROCESSES;i++){
      write(pipes[i][1],&num_points,sizeof(int)); //write number of points
      write(pipes[i][1],&dims,sizeof(int)); //write number of dimensions
      write(pipes[i][1], data, num_points * (dims+1) * sizeof(double));
    }

    if(pipe(pipes[i]) == -1){
        err();
    }
    int piece = points / NUM_PROCESSES;
    for(int x=0;x<NUM_PROCESSES;x++){
        int pid = fork();

        if(pid == 0){
            //child
            close(pipes[x][0]); //close reading for child
            //read data from pipes.
            int num_points,dims;
            read(pipes[i][0], &num_points, sizeof(int) ); //read num points
            read(pipes[i][0], &dims, sizeof(int) ); // read num dims

            double** data = calloc(num_points,sizeof(double));
            read(pipes[i][0],data[i],sizeof(double) * (dims +1) * num_points); //read data!!

            trainWorker(x,data,num_points,dims,pipes[x][1]);
            return 0;
        } else{
            //parent
            close(pipes[x][1]);
        }
    }
    //adding up the weights for all processes
    double* weights_final = calloc(dims+1,sizeof(double));
    for(int i=0;i<NUM_PROCESSES;i++){
        double* weights = calloc(dims+1,sizeof(double));
        read(pipes[i][0], weights,sizeof(double)*dims+1);
        for(int x=0;x<(dims+1);x++{
            weights_final[x] += weights[x];
        }
    }
    //final averaging of the weighst for this computer
    for(int i=0;i<(dims+1);i++){
        weights_final[i] = weights_final[i] / NUM_PROCESSES;
    }
    for(int i=0;i<points;i++) free(data[i]);
    free(data);
    return 0;
}

void trainWorker(int id,double** data, int num_points, int dims){
    double* weights = calloc(dims + 1,sizeof(double));
    weights = regress(weights,data,dims,num_points, 0.01);
    printf("[Worker %d]done!!!!!. weights are being sent", id);
    write(pipe_fd, weights, sizeof(double) * (dims + 1));
    free(weights);
    exit(0);
}
