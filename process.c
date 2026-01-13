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
        if(pipe(pipes[i]) == -1){
            err();
        }
        int piece = points / NUM_PROCESSES;
        for(int i=0;i<NUM_PROCESSES;i++){
            int pid = fork();

            if(pid == 0){
                //child
                int start = i * piece;
                int end = (i+1) * piece;
                close(pipes[i][0]); //close reading for child
                trainWorker(i,data,start,end,dims,pipes[i][1]);
                return 0;
            } else{
                //parent
                close(pipes[i][1]);
            }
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
        weights_final = weights_final/NUM_PROCESSES;
    }
    for(int i=0;i<points;i++) free(data[i]);
    free(data);
    return 0;
}

void trainWorker(int id,double** data, int start_row, int end_row, int dims){
    data += start_row;

    double* weights = calloc(dims + 1,sizeof(double));
    weights = regress(weights,data,dims,end_row -start_row, 0.01);
    printf("[Worker %d]done!!!!!. weights are being sent", id);
    write(pipe_fd, weights, sizeof(double) * (dims + 1));
    free(weights);
    exit(0);
}