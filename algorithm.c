#include "Data_Generate.h"

double equation(double* weights, double* data_row, int dims){
    // y = p1 * x1 + p2 * x2 ... pn * xn + b
    double total =0;
    for(int i=0;i<=dims;i++){
        total += weights[i] * data_row[dims + 1];
    }
    return total;
}

double loss(double* weights, double* data_row,int dims){
    return equation(weights,data_row,dims) - data_row[0];
}

double gradient(double* weights, double** data, int dims,int points, int learningRate){
    // gradient: partial derivative with respect to p_subn of parameter of 1/2m * (sum of all data points (yhat - y) ^ 2)
    double* grad = calloc(dims + 1,sizeof(double));//
    for(int i=0;i<points;i++) {

        double* data_row = data[i];

        double error = loss(weights,data_row,dims);
        for(int x=0;x<=dims;x++){
            grad[x] += error * data_row[x+1];
        }
    }
    double gradavg = 0;
    for(int i=0;i<dims+1;i++){
        gradavg = grad[i] / points;
        weights[i] -= gradavg * learningRate;
    }
    free(grad);
    return gradavg;
}

double* regress(double* weights, double** data, int dims,int points, int learningRate,char* filename){
  double grad = gradient(weights,data,dims,points,learningRate); //initial grad
  while(grad > 0.1){
    grad = gradient(weights,data,dims,points,learningRate); //run grad descent
  }
  return weights;
}

void average(char* filename,int dims){
  char line[1000];
  int count = 0;
  double* weights = 0;
  FILE* file = fopen(filename,"r");
  if(file != NULL){
    while(fgets(line,sizeof(line),file)){
      for(int i=0;i<dims;i++){
        sscanf(line,"%lf",&weights[i]);
        count++;
      }
    }
    printf("estimated function:")
    for(int i=0;i<dims;i++){
      *weights = *weights / count;
      printf("%f + ",*weights);
    }
  }
}
