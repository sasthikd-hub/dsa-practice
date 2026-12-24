#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void findMinMax(int arr[], int n, int *min, int *max) {
    int *p = arr;
    *min = *p;
    *max = *p;
    for(int i = 1; i<n; i++){
        if(*p < *min){
            *min = *p;
        }
        if(*p > *max ){
            *max = *p;
        }
        p++;
    }
}

void reverseArray(int *arr, int n) {
    
    int *p = arr;
    int *left = arr;
    int *right = arr + n - 1;

    while(left<right){
    for(int i=0; i<n/2; i++){
        swap(left,right);
        left++;
        right--;
    }

    }
}


int main(void) {

    int x = 10, y = 20;
    int arr[] = {12, 5, 8, 42, 3, 19};
    int n = sizeof(arr) / sizeof(arr[0]);
    int min, max;
    int arr2[] = {10, 20, 30, 40, 50};

    findMinMax(arr, n, &min, &max);

    swap(&x, &y);

    reverseArray(arr2,5);

    printf("%d %d", x, y);
    printf("Minimum: %d\n", min);
    printf("Maximum: %d\n", max);

    for (int i = 0; i < 5; i++) {
        printf("%d ", arr2[i]);
    }

    return 0;
}