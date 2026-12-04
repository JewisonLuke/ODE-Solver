#ifndef SOLVE_H
#define SOLVE_H

#define ln2 0.6931471806f
#define e 2.7182818285f
#define tolerance 0.000001f
#define h 0.0001f
#define PI 3.1415926536f

float cosine(float x);
float sine(float x);
float tangent(float x);
int factorial(int val);
float powerI(float val, int power);
float ePower(float val);
float ln(float val);
float absoluteVal(float val);
float power(float op1, float op2);
int pushF(float input, float* eqStack, int* eqStackTop);
float popF(float* eqStack, int* eqStackTop);
float equation(char* postFix, int postFixIdx, float* inputs);
float derivative(char* postFix, int postFixIdx, float xVal);
float solveNewton(char* postFix, int postFixIdx, float startVal);
void newton(char* postFix, int postFixIdx, float xi, float xf, float dx, float* x, float* y, float* zeros, int* size);
void RK4(char* postFix, int postFixIdx, float xi, float xf, float dx, float* x, float* y, int numIcs, float* ICS);
int solveInputEq(char* postFix, int postFixIdx, int eqType, float xi, float xf, float dx, float* x, float* y, float* zeros, int* size, int numIcs, float* ICS);

#endif