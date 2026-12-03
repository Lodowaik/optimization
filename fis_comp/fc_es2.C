#include <stdio.h>
#include <math.h>

//Define the factorial of a generic integer and non negative number

int f(int n){
         int prod = 1;
         for (int i = 1; i <= n; i++) {
        prod = prod*i;}
	if (n<0) {printf("ERROR: n is negative!\n");}
			else {printf("n is positive or equal to zero\n");}
    
    return prod;
    }

int main() {  int n = 4;
    printf("DEBUG\n");
    printf("This program performs the factorial of the number %d, giving %d as a result. \n", n, f(n));
    return 0;
    }

