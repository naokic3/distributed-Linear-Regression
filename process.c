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
            
        }
    }
}

