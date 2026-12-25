#include <stdio.h>

void changePointer(int **p, int *newAddress) {
    *p = newAddress;
}

void swapPointers(int **p, int **q) {
    int *temp = *p;
    *p = *q;
    *q = temp;
}

int main(void) {
    int a = 40, b = 50;

    // Redirect ptr from a to b.
    int *ptr = &a;
    printf("Before change: %d\n", *ptr);
    changePointer(&ptr, &b);
    printf("After change: %d\n", *ptr);

    // Swap the addresses stored in p and q.
    int *p = &a;
    int *q = &b;
    printf("Before swap: %d %d\n", *p, *q);
    swapPointers(&p, &q);
    printf("After swap: %d %d\n", *p, *q);
    printf("Original values: %d %d\n", a, b);

    return 0;
}
