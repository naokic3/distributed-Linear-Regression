#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include "Data_Generate.h"
#define NUM_PROCESSES 28

/// 1 is WRITE END, 0 is READ END



void err_dg(){
    printf("Error: %s\n", strerror(errno));
    exit(0);
}

int main(int argc, char *argv[]){
    // call data generate.
    char* filename = "data.txt";
    FILE* file = fopen(filename, "r");
    if(!file){
        perror("Cannot open file");
        exit(1);
    }
    
    int num_points, dims;
    fscanf(file, "%d %d", &num_points, &dims);
    double** data = calloc(num_points, sizeof(double*));
    for(int i=0; i<num_points; i++){
        data[i] = calloc(dims+2, sizeof(double));
        for(int j=0; j<dims+2; j++){
            fscanf(file, "%lf", &data[i][j]);
        }
    }
    fclose(file);
    printf("loaded data from file!!! num_points: %d, dims: %d\n", num_points, dims);




    // _____-----NOW ACTUAL PROCESSING------------------------------------------------------------------------

    int pipes[NUM_PROCESSES][2];
    for(int i=0;i<NUM_PROCESSES;i++){
        if(pipe(pipes[i]) == -1){
            err_dg();
        }
    }
    printf("initialized pipes! \n");
    double** data_ptr = data;
    int piece = num_points / NUM_PROCESSES;
    for(int i=0;i<NUM_PROCESSES;i++){
        //write num points and dims first
        write(pipes[i][1], &piece, sizeof(int));             //writing num points
        write(pipes[i][1], &dims, sizeof(int));              //writing num dims
        for(int x=0; x<(piece); x++){
            write(pipes[i][1], data_ptr[x], sizeof(double) * (dims+2));
        }
        data_ptr += (piece); //move pointer forward
    }
    printf("sent data to workers!! each piece is %d\n\n\n", piece);



    //WORKER SECTION
    for(int x=0;x<NUM_PROCESSES;x++){
        int pid = fork();

        if(pid == 0){
            //child
            //read data from pipes.
            int num_pointsR,dimsR;
            read(pipes[x][0], &num_pointsR, sizeof(int) ); //read num points
            read(pipes[x][0], &dimsR, sizeof(int) ); // read num dims
            
            double** dataR = calloc(num_pointsR,sizeof(double*));
            for(int i=0;i<num_pointsR;i++){
                dataR[i] = calloc(dimsR +2,sizeof(double));
                read(pipes[x][0],dataR[i],sizeof(double) * (dimsR +2));      //read data!!
            }
            //close(pipes[x][0]); // DONE READING

            //printf("Worker %d received num_points: %d, dims: %d\n", x, num_pointsR, dimsR);
            trainWorker(x,dataR,num_pointsR,dimsR,pipes[x][1]);
            //close(pipes[x][1]);
            exit(0);
        }else{

        }
    }


    ////WAIT FOR CHILDREN TO FINSIH THEN
    for(int i=0;i<NUM_PROCESSES;i++){
        wait(NULL);
        //printf("Worker %d has finished PARENT SIDE\n", i);
    }

    printf("All workers have finished training!! Now collecting weights\n");
    //adding up the weights for all processes
    double* weights_final = calloc(dims+1,sizeof(double));
    for(int i=0;i<NUM_PROCESSES;i++){
        double* weights = calloc(dims+1,sizeof(double));

        read(pipes[i][0], weights,sizeof(double)*(dims+1));
        for(int x=0;x<(dims+1);x++){
            weights_final[x] += weights[x];
        }
    }
    //final averaging of the weighst for this computer
    for(int i=0;i<(dims+1);i++){
        weights_final[i] = weights_final[i] / NUM_PROCESSES;
    }
    printf("Final weights:\n");
    for(int i=0;i<(dims+1);i++){
        printf("%f ",weights_final[i]);
    }
    printf("\n");

    for(int i=0;i<num_points;i++) free(data[i]);
    free(data);

    return 0;
}


void trainWorker(int id,double** data, int num_points, int dims,int pipefd){
    //printf("Worker %d starting training\n", id);
    double* weights = calloc(dims + 1,sizeof(double));

    weights = regress(weights,data,dims,num_points, 0.0001);
    //printf("Worker %d STEP2\n", id);
    write(pipefd, weights, sizeof(double) * (dims + 1));
    //printf("Worker %d sent weights and exiting\n", id);
    free(weights);
}
