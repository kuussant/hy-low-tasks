#include <stdio.h>
#include <stdlib.h>
#include "factorial.h"

void local_tests(void) {
    // You can use this file for testing functions locally

    // int n = 100;
    
    // char *result;
    // for (int m = 1; m <= n; m++) {
    //     result = factorial(m);
    //     printf("The factorial of %d is %s\n", m, result);
    // }

    int n = 1000;
    char* result = factorial(n);
    printf("The factorial of %d is %s\n", n, result);
    
    free(result);
}
