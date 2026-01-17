#include "Data_Generate.h"

int main(int argc, char *argv[]){
    if(argc != 3){
        printf("Usage: ./generate <num_points> <dims>\n");
        exit(1);
    }
    int points = atoi(argv[1]);
    int dims = atoi(argv[2]);
    data_generate(points, dims);
    return 0;
}