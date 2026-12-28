#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int age;
    char name[50];
    float marks;
}Student;

void display(Student s){

    printf("Student name is : %s\n",s.name);
    printf("Student age is: %d\n",s.age);
    printf("Student marks is: %.2f\n\n",s.marks);

}

void updateMarks(Student s) {
    s.marks = 100;
    printf("Inside function: %.2f\n", s.marks);
}

Student addBonus(Student s, float bonus){

    s.marks+=bonus;

    return s;

}

void displayPointer(Student *s){

    printf("Student name is : %s\n",s->name);
    printf("Student age is: %d\n",s->age);
    printf("Student marks is: %.2f\n",s->marks);

}

void addBonusPointer(Student *s, float bonus){

    s->marks+=bonus;

}

void displayAll(Student *s, int n){

    for(int i=0;i<n;i++){

        displayPointer(s+i);

    }

}

void createStudent(void) {

    Student *d = malloc(sizeof(Student));

    if(d == NULL){
        printf("Allocation unsuccessful!\n");
        return;
    }

    printf("Enter the age: ");
    scanf("%d",&d->age);
    printf("Enter the name: ");
    scanf("%49s",d->name);
    printf("Enter the marks: ");
    scanf("%f",&d->marks);

    displayPointer(d);

    free(d);
}

Student *allocateStudent(void) {

    Student *d = malloc(sizeof(Student));

    if(d == NULL){
        printf("Allocation not successful!\n");
        return NULL;
    }

    printf("Enter the age: ");
    scanf("%d",&d->age);
    printf("Enter the name: ");
    scanf("%49s",d->name);
    printf("Enter the marks: ");
    scanf("%f",&d->marks);

    return d;
}

int main(void){

    Student a = {18,"John",94.1};
    Student students[3] = {{13,"Johhny",59.54},
                           {18,"Johnathan",84.57},
                           {19,"Johnaky",98}};
    float bonus;


    printf("Before function: \n");

    display(a);

    updateMarks(a);

    printf("After function: \n");

    display(a);

    printf("Enter the bonus: ");
    scanf("%f",&bonus);

    a = addBonus(a,bonus);

    displayPointer(&a);

    printf("Enter the bonus: ");
    scanf("%f",&bonus);

    addBonusPointer(&a,bonus);

    displayPointer(&a);

    printf("\n");

    displayAll(students,3);

    createStudent();

    Student *ptr = allocateStudent();

    if(ptr == NULL){
        printf("Allocation unsuccessful!\n");
        return 1;
    }

    displayPointer(ptr);

    free(ptr);

    return 0;
}