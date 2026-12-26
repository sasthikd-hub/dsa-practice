#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    int age;
    float marks;
} Student;

int main(void) {

    int n;

    printf("Enter the number of students: ");
    
    
    if(scanf("%d",&n) != 1 || n<1){
        printf("Invalid number of students!");
        return 1;
    }

    Student *p = malloc(n*sizeof(Student));

    if(p == NULL){
        printf("Allocation unsuccessful!");
        return 1;
    }

    Student *topper = p;

    for(int i=0; i<n; i++){
        printf("Enter student name: ");
        scanf("%49s",(p+i)->name);
        printf("Enter age: ");
        scanf("%d",&(p+i)->age);
        printf("Enter you marks: ");
        scanf("%f",&(p+i)->marks);
        if((p+i)->marks > topper->marks){
            topper = p+i;
        }
    }

    for(int i = 0; i<n; i++){
    printf("%s\n",(p+i)->name);
    printf("%d\n",(p+i)->age);
    printf("%.2f\n",(p+i)->marks);
    }

    printf("the max is %f\n", topper->marks);
    printf("the top student is: %s\n", topper->name);

    free(p);

    return 0;
}