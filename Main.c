#include <stdio.h>
#include <stdlib.h>
#include "Interpret.h"
#include "Solve.h"
#include "Graph.h"

#define INPUT_SIZE 100

int main() {
    char* input = (char*)malloc(INPUT_SIZE);
    char* oneSideInput = (char*)malloc(INPUT_SIZE);
    if (input == NULL) {
        printf("Memory Allocation Failed\n");
        return 3;
    }    
    
    printf("Enter Equation: ");
    fgets(input, INPUT_SIZE, stdin);

    int inputIdxNum = strSize(input, 1);
    if (inputIdxNum == INPUT_SIZE) {
        printf("Input too large\n");
        return 1;
    }

    char* postFix = (char*)malloc(INPUT_SIZE);
    int postFixIdx;
    if (postFix == NULL) {
        printf("Memory Allocation Failed\n");
        return 3;
    }

    int eqType = interpret(input, inputIdxNum, postFix, &postFixIdx, oneSideInput);
    if (eqType < 0) {
        return 2;
    }
    int order = findMaxOrder(input, inputIdxNum);
    int numIcs = 0;
    float* ICS = (float*)malloc((order + 1) * sizeof(float));
    if (ICS == NULL) {
        printf("Malloc Failed\n");
        return 4;
    }

    if (eqType == 3) {
        printf("Entered a differential equation. Enter %d initial conditions.\n", order);
        printf("x = ");
        numIcs += scanf("%f", ICS);
        numIcs--; // shouldn't actually count x
        printf("y = ");
        numIcs += scanf("%f", ICS + 1);
        for (int i = 2; i < order + 1; i++) {
            printf("y");
            for (int j = 0; j < i - 1; j++) {
                printf("\'");
            }
            printf(" = ");
            numIcs += scanf("%f", ICS + i);
        }

        if (numIcs != order) {
            printf("Invalid IC entries\n");
            return -1;
        }
    }

    /*ICS[0] = 0.0f; // x val
    ICS[1] = 1.0f; // y val
    ICS[2] = 0.0f; // y val */

    //return 0;
    float xi = -50.0f;
    float xf = 50.0f;
    float dx = 0.01f;

    printf("Enter viewing window\n");
    printf("xi = ");
    while (scanf("%f", &xi) != 1) {
        printf("Invalid entry\n");
    }
    printf("xf = ");
    while (scanf("%f", &xf) != 1) {
        printf("Invalid entry\n");
    }
    
    int numPoints = (int)((xf - xi) / dx) + 1;
    float* x = (float*)malloc(sizeof(float)*numPoints);
    float* y = (float*)malloc(sizeof(float)*numPoints);
    float* zeros = (float*) malloc(sizeof(float)*numPoints);
    int size = 0;
    if (x == NULL || y == NULL || zeros == NULL) {
        printf("Malloc Failed\n");
        return 4;
    }
    if (eqType == 3 && (ICS[0] < xi || ICS[0] > xf)) {
        printf("Initial conditions not in bounds");
        return 5;
    }
    solveInputEq(postFix, postFixIdx, eqType, xi, xf, dx, x, y, zeros, &size, numIcs, ICS);

    if (eqType == 1) {
        printf("%d Zeroes\n", size);
    }
    if (eqType == 1 && zeros != NULL) {
        for (int i = 0; i < size; i++) {
            printf("Zero %d: %f\n", i + 1, zeros[i]);
        }
    }

    graph(x, y, xi, xf, numPoints, input);

    //printf("%s\n", input);

    free(input);
    free(oneSideInput);
    free(postFix);
    free(ICS);
    free(x);
    free(y);
    free(zeros);
    return 0;
}