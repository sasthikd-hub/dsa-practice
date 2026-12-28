#include <stdio.h>

typedef struct{
    int age;
    char name[50];
    float marks;
}Student;

void changeStudent(Student **p, Student *newStudent) {

    *p = newStudent;

}

int main(void) {

    Student a = {18, "John", 95};
    Student b = {19, "Arjun", 85};

    Student *selected = &a;

    printf("Before: %s\n", selected->name);

    changeStudent(&selected,&b);

    printf("After: %s\n", selected->name);

    return 0;
}