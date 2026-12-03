#include <stdio.h>                                                                                                                              #include <math.h>                                                                                                                                                                                                                                                                               //Exercise 3: Simulation of a simple harmonic oscillator. It is described by the equation of motion ma + kx = 0, where m is the mass of the oscillator, a its acceleration, k is the spring constant and x is the displacement from the equilibrium position. Numerical resolution of the problem using the Velvet integration method.

         int h0 = 100;
         int v0 = 10;
         double g = 9.81;
         int m = 1;
         double delta_t = 0.1;

double h(double t){
        return h0 + v0 * t - 0.5 * 9.81 * pow(t, 2);
   }
