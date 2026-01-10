#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double equation(double* weights, double* data_row, int dims){
    // y = p1 * x1 + p2 * x2 ... pn * xn + b
    double total =0;
    for(int i=0;i<=dims;i++){
        sum += weights[i] * row[dims + 1];
    }
    return sum;
}

double loss(double* weights, double* data_row,int dims){
    // MSE
    int diff = data_row[0] - equation(weights,data_row,dims); 
    return diff * diff;
}




void gradient(double* weights double** data, int dims){
    //l
    // gradient for params: partial derivative 
    // gradient for bias: 
}