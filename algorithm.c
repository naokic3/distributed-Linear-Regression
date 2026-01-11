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
    int diff = data_row[0] - equation(weights,data_row,dims); 
    return diff;
}




void gradient(double* weights double** data, int dims,int points, int learningRate){
    // gradient: partial derivative with respect to p_subn of parameter of 1/2m * (sum of all data points (yhat - y) ^ 2)
    int loss = 0;
    for(int i=0;i<points+1;i++) {
        double* data_row = data[i];
        loss += loss(weights,data_row,dims);
    }

    for(int i=0;i<dims+1;i++){
        int grad = loss * data[i] / points;
        
        weights[i] -= grad * learningRate;
    }

}