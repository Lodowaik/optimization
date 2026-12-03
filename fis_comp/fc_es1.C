#include <stdio.h>
#include <math.h>

// Define the function: Sum of the first squares

int f(int n){
	 int sum = 0;
	 for (int i = 1; i <= n; i++) {
        sum = sum + pow(i, 2);
    }
    return sum;
    }

int main() {
	int n = 4;
    printf("DEBUG\n");
    printf("This program performs the sum of the first %d squares, giving %d as a result. \n", n, f(n));
    return 0;
    }

