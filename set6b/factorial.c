#include <stdlib.h>
#include <string.h>
#include "factorial.h"

static void reverse(char* str) {
    int l_i = 0;
    int r_i = strlen(str) - 1;

    while (l_i < r_i) {
        char left = str[l_i];
        str[l_i] = str[r_i];
        str[r_i] = left;
        l_i++;
        r_i--;
    }
}

char* factorial(int n) {
    int capacity = 8;
    int size = 1;

    char* res = malloc(capacity + 1); // ensure extra byte for null terminator

    res[0] = 1 + '0';

    for (int k = 1; k <= n; k++) {
        int i = 0;
        int carry = 0;
        int remain = 0;
        int val;

        while (1) {
            val = ((res[i] - '0') * k) + carry;
            remain = val % 10;
            res[i] = remain + '0';
            carry = val / 10;

            if (i + 1 == size) {
                // add carry to a new last byte
                if (carry > 0) {
                    i++;
                    size++;
                    
                    if (size > capacity) {
                        capacity *= 2;
                        res = realloc(res, capacity + 1);
                    }

                    // if carry has more than 2 digits, process it
                    if (carry > 9) {
                        res[i] = 0 + '0';
                        continue;
                    }

                    res[i] = carry + '0';
                }
                
                break;
            }

            i++;
        }
    }

    res[size] = '\0';

    reverse(res);

    return res;
}
