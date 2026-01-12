#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "Data_Generate.h"

double equation(double* weights, double* data_row, int dims){
    // y = p1 * x1 + p2 * x2 ... pn * xn + b
    double total =0;
    for(int i=0;i<=dims;i++){
        total += weights[i] * row[dims + 1];
    }
    return total;
}

double loss(double* weights, double* data_row,int dims){
    return equation(weights,data_row,dims) - data_row[0];
}

double gradient(double* weights double** data, int dims,int points, int learningRate){
    // gradient: partial derivative with respect to p_subn of parameter of 1/2m * (sum of all data points (yhat - y) ^ 2)
    double* grad = calloc(dims + 1,sizeof(double));//
    int loss = 0;
    for(int i=0;i<points;i++) {

        double* data_row = data[i];

        double error = loss(weights,data_row,dims);
        for(int x=0;x<=dims;x++){
            grad[x] += error * data_row[x+1];
        }
    }

    for(int i=0;i<dims+1;i++){
        double gradavg = grad[i] / points;
        weights[i] -= gradavg * learningRate;
    }
    free(grad);
    return gradavg;
}
double gradientMultipleProcess(double* weights double** data, int dims,int points, int learningRate){
    // gradient: partial derivative with respect to p_subn of parameter of 1/2m * (sum of all data points (yhat - y) ^ 2)
    double* grad = calloc(dims + 1,sizeof(double));//
    int loss = 0;
    for(int i=0;i<points;i++) {

        double* data_row = data[i];

        double error = loss(weights,data_row,dims);
        for(int x=0;x<=dims;x++){
            grad[x] += error * data_row[x+1];
        }
    }

    for(int i=0;i<dims+1;i++){
        double gradavg = grad[i] / points;
        weights[i] -= gradavg * learningRate;
    }
    free(grad);
    return gradavg;
}
void regress(double* weights double** data, int dims,int points, int learningRate,char* filename){
  double grad = 0;
  while(gradient() > 0.1){
    double = gradient(weights,data,dims,points,learningRate); //run grad descent
  }
  //write into file
  int fd = open(filename,O_WRONLY|O_CREAT|O_TRUNC,0644);
  if(fd < 0){
      err();
  }
  char buffer[50000];

  for(int i=0;i<points;i++){
      int count =0;
      count += sprintf(buffer + offset,"%f",weights[0]);
  }
  write(fd, buffer, count);
  close(fd);
}

void average(char* filename){
  char line[1000];
  int count = 0;
  double* weights = 0;
  FILE* file = fopen(filename,"r");
  if(file != NULL){
    while(fgets(line,sizeof(line),file)){
      for(i=0;i<dims;i++){
        *weights = *line;
        weights++;
        line++;
        count++;
      }
    }
    printf("estimated function:")
    for(i=0;i<dims;i++){
      *weights = *weights / count;
      printf("%d + ",*weights);
    }
  }
}
