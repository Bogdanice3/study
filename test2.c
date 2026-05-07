#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

#define AND &&
#define OR ||

double lagrange(double *x, double *y, int m, double val){
    double result = 0.0;

    for(int i=0; i<m; i++){
        double term = y[i];

        for(int j=0; j<m; j++){
            if(j != i){
                term = term * (val - x[j]) / (x[i] - x[j]);
            }
        }
        result += term;
    }
    return result;
}

int main(){
    double x[10] = {
    1000000, 2000000, 3000000, 4000000,  5000000,
    6000000, 7000000, 8000000, 9000000, 10000000
};
    double y[10] = {
    0.2670, 0.5587, 0.8510, 1.2657, 1.6087,
    1.9623, 2.2573, 2.7950, 2.9697, 3.4027
};

    double krok = (x[9] - x[0]) / (6 * 10);

    double start_integral = x[0] - 5 * krok;
    double end_integral = x[9] + 5 * krok;
    int total = 6 * 10 + 5+ 5;


    for (int i = 0; i < total; i++){
        double xi = start_integral + i * krok;
        double yi = lagrange(x, y, 10, xi);
        printf("%.0f  %.6f\n", xi, yi);
    }

    double test_x[5] = {500000, 1200000, 5500000, 9800000, 11000000};

    for (int i = 0; i < 5; i++) {
        double predicted = lagrange(x, y, 10, test_x[i]);
        printf("n=%.0f  Lagrange=%.4f\n", test_x[i], predicted);
    }

    return 0;
}