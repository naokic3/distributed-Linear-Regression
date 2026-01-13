// generates the random sample of data with a specified y = mx_1 + mx_2 ...mx_n + b equation, then writes it into a file.


//WRITE ERROR FUNCTIOn---
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

#include "Data_Generate.h"
#include <math.h>

void err_dg(){
    printf("Error: %s\n", strerror(errno));
    exit(0);
}


double randomDouble(double min, double max){
    return (double) rand() / RAND_MAX * (max - min) + min;
}

double NormalDSampler(int std, int mean){ //generates a random number based on a mean and std from the normal distribution

        double u = (double)rand() / RAND_MAX;
        double v = (double)rand() / RAND_MAX;
        while(u ==0.0){ // no errs (divide by 0)
            u = (double) rand() / RAND_MAX;
        }
        double num = sqrt(-2.0 * log(u)) * cos(2.0 * PI * v);
        return mean + (num * std);

}


int main(int argc, char *argv[]){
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

    srand(time(NULL));


    /////////////// DATA GENERATION //////////////////////
    //randomly get true weights and bias
    double* trueWeights = calloc(dims+1, sizeof(double)); //will have same format as dataPoints array: first entry is empty, weights * dims
    double trueBias = randomDouble(-100,100);
    for(int i=1;i<=dims;i++){
        trueWeights[i] = randomDouble(-10,10);
    }
    printf("True equation:\n");
    for(int i=1;i<dims;i++){
        printf("%f * x(%d) + ",trueWeights[i],i+1);
    }
    printf(" %f\n\n",trueBias);


    double** dataPoints = calloc(points, sizeof(double*)); //initialize memory for all data
    for(int i=0;i<points;i++){ //initialize memory for each datapoint n dimensins
        dataPoints[i] = calloc(dims+2, sizeof(double));
    }



    for(int i=0;i<points;i++){
        double Y = 0;
        for(int x=1;x<=dims;x++){  /// FORMAT IS y =mx +b-----  data[i][0] = y, data[i][1] = x1 ... data[i][dims + 1] = Bias
            dataPoints[i][x] = randomDouble(-10,10);   // random init dataPoints
            Y += dataPoints[i][x] * (trueWeights[x] + NormalDSampler(0.1,0)); // solve for y while adding random noise to weights
        }
        //for speed compute, place 1 for bias multiplier
        dataPoints[i][dims + 1] = 1;

        //add bias + noise
        Y += trueBias + NormalDSampler(1,0);
        dataPoints[i][0] = Y;


    }

    printf("Data Generation has completed. Data is approx %lf MegaBytes large!\n", (double)points * (dims+2) * sizeof(double) / 1000000.0);
    printf("Now saving data to file!\n");
    saveData(filename, points,dims,dataPoints);
    printf("data has been saved to %s\n",filename);
    free(trueWeights);
    for(int i=0;i<points;i++){
        free(dataPoints[i]);
    }
    free(dataPoints);
    return 0;


}


void saveData(char* filename, int points, int dims, double** data){//write data into a file!
    int fd = open(filename,O_WRONLY|O_CREAT|O_TRUNC,0644);
    if(fd < 0){
        err_dg();
    }
    char buffer[50000];
    int count = sprintf(buffer, "%d %d\n", points, dims);
    write(fd, buffer, count);
    for(int i=0;i<points;i++){
        int count =0;
        count += sprintf(buffer + count,"%f ",data[i][0]);
        for(int x=1;x<=dims+1;x++){
            count += sprintf(buffer+count,"%f ",data[i][x]);
        }
        count += sprintf(buffer +count,"\n");
        write(fd, buffer, count);
    }
    close(fd);
}
