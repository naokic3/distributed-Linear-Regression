
#include "Data_Generate.h"
#define NUM_PROCESSES 6
#include <time.h>
/// 1 is WRITE END, 0 is READ END


double* regressionFULL(double* shared, int num_points, int dims){
    //clock
    fflush(stdout);
    fflush(stderr);
    pid_t original_pid = getpid();
    time_t program_start = time(NULL);

    //call data generate.

    // char* filename = "data.txt";
    // FILE* file = fopen(filename, "rb");
    // if(!file){
    //     perror("Cannot open file");
    //     exit(1);
    // }
    // int num_points, dims;
    // fread(&num_points, sizeof(int), 1, file);
    // fread(&dims, sizeof(int), 1, file);  //num points / dims

    //GET SHARED MEMORY .........................-------------------------------------------------------------------------------------------
    int rowSize = dims + 2; 
    // long long total_size = num_points * rowSize * sizeof(double);
    // int shmid = shmget(IPC_PRIVATE, total_size, IPC_CREAT | 0666);
    // if(shmid < 0){
    //     err_dg();
    // }
    // double* shared = (double*)shmat(shmid, NULL, 0);
    // if(shared == (double*)-1){
    //     err_dg();
    // }
    // printf("shared memory allocated! size: %lld bytes\n", total_size);



    // //--------------LOAD DATA INTO SHARED MEMORY-----------------------------------------------------------------------------------------------
    // //double** data = calloc(num_points, sizeof(double*));
    // for(int i=0; i<num_points; i++){
    //     fread(&shared[i*rowSize], sizeof(double), rowSize,file);
    // }
    // fclose(file);
    
    // printf("loaded data from file!!! num_points: %d, dims: %d\n", num_points, dims);



    // _____-----NOW ACTUAL PROCESSING----------------------------------------------------------------------------------------------------------

    int RESULTpipes[NUM_PROCESSES][2];
    for(int i=0;i<NUM_PROCESSES;i++){
        if(pipe(RESULTpipes[i]) == -1){
            err_dg();
        }
    }

    //printf("initialized result pipes! \n");
    int piece = num_points / NUM_PROCESSES;
        //printf("[PID %d] Distributing %d points to %d local workers \n", 
        //   getpid(), num_points, NUM_PROCESSES);
   // printf("sent data to workers!! each piece is %d\n\n\n", piece);


    //WORKER SECTION
    for(int x=0;x<NUM_PROCESSES;x++){
        int pid = fork();
        if(pid == 0){
            close(RESULTpipes[x][0]);                     
            for(int i = 0; i < NUM_PROCESSES; i++){
               if(i != x){
                  close(RESULTpipes[i][0]);
                   close(RESULTpipes[i][1]);
               }
                }
            
            
            //CHILD PROCESS
            int start = x * piece;
            int pointsC = piece;
            double** dataC = calloc(pointsC, sizeof(double*));
            for(int i=0; i<pointsC; i++){
                // Point directly to shared memory (no copying!)
                dataC[i] = &shared[(start + i) * rowSize];
            }
            trainWorker(x,dataC,pointsC,dims,RESULTpipes[x][1]);
            //close(pipes[x][1]);
            exit(0);
        }else if(pid > 0){
            close(RESULTpipes[x][1]);
        }else{
            printf("fork failed");
            exit(0);            
            }
    }



    //PARENT SECTION-----------------------------------------------------------------------------------------------------------------------
    for(int i=0; i<NUM_PROCESSES; i++){
        close(RESULTpipes[i][1]);
    }

    ////WAIT FOR CHILDREN TO FINSIH THEN
    for(int i=0;i<NUM_PROCESSES;i++){
        //printf("parent waiting for worker %d to finish\n", i);
        wait(NULL);
        //printf("Worker %d has finished PARENT SIDE\n", i);
    }

    //printf("All workers have finished training!! Now collecting weights\n");
    //adding up the weights for all processes
    double* weights_final = calloc(dims+1,sizeof(double));
    for(int i=0;i<NUM_PROCESSES;i++){
        double* weights = calloc(dims+1,sizeof(double));

        read(RESULTpipes[i][0], weights,sizeof(double)*(dims+1));
        
        for(int x=0;x<(dims+1);x++){
            weights_final[x] += weights[x];
        }
        free(weights);
        close(RESULTpipes[i][0]);
    }
    //final averaging of the weighst for this computer
    for(int i=0;i<(dims+1);i++){
        weights_final[i] = weights_final[i] / NUM_PROCESSES;
    }
    //printf("Final weights:\n");
    //for(int i=0;i<(dims+1);i++){
    //    printf("%f ",weights_final[i]);
    //}
    //printf("\n");


    time_t program_end = time(NULL);
    double total_time = difftime(program_end, program_start);
    //printf("Total program time: %f seconds\n", total_time);
    shmdt(shared);
        if(getpid() != original_pid){
        printf("[errr] Child process %d overrunning exit\n", getpid());
        exit(0);
    }
    return weights_final;
}


void trainWorker(int id,double** data, int num_points, int dims,int pipefd){
    //printf("Worker %d starting training\n", id);
    double* weights = calloc(dims + 1,sizeof(double));

    weights = regress(weights,data,dims,num_points, 0.0001);
    //printf("Worker %d STEP2\n", id);
    write(pipefd, weights, sizeof(double) * (dims + 1));
    //printf("Worker %d sent weights and exiting\n", id);
    close(pipefd);
    free(weights);
    exit(0);
}
