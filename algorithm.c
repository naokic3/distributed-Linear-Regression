#include "Data_Generate.h"
double gradient(double* weights, double** data, int dims,int points, double learningRate){
    // gradient: partial derivative with respect to p_subn of parameter of 1/2m * (sum of all data points (yhat - y) ^ 2)
  double grad[dims+1];
  memset(grad, 0, sizeof(double) * (dims + 1));
  double lrdivpts = learningRate / (double) points;
  for(int i=0;i<points;i++){
    double* data_row = data[i];
    double pred = 0; 
    for(int x=0;x <= dims;x++){
      pred += weights[x] * data_row[x+1]; 
    }

    double error = pred - data_row[0];

    for(int x=0;x<=dims; x++){
      grad[x] += error * data_row[x+1];  
    }
    }
    double gradmag = 0;
    for(int i = 0; i <= dims; i++){
      double gradavg = grad[i] * lrdivpts;
      weights[i] -= gradavg;
      gradmag += gradavg * gradavg;
    }

  return sqrt(gradmag) / learningRate;
}

double* regress(double* weights, double** data, int dims,int points, double learningRate){
  //set random initial weights
  for(int i=0;i<dims+1;i++){
    weights[i] = 0.1;
  }
  int iter = 0;
  double grad = gradient(weights,data,dims,points,learningRate); //initial grad
  double prevGrad = 1e10;
  while(grad > 0.2){
    grad = gradient(weights,data,dims,points,learningRate); //run grad descent
    
    if(grad < prevGrad){
              learningRate *= 1.1;  
  }else{
            learningRate *= 0.9;  
    }
    if(learningRate > 1.0) {learningRate = 1.0;}
        if(learningRate < 1e-7) {learningRate = 1e-7;}
  iter++;
  prevGrad = grad;
  }
  return weights;
}

