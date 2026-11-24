#include <stdio.h>
#include <string.h>

int main(){

    //struct allows us to group different types of data items under a single name
    
    struct perosnal_data
    {
        char name[100];     // member
        int dob;            // member

    } monish,venkat,naresh; //instances
    
    struct perosnal_data p1,p2;
    
    printf("Enter name of 1st person: ");

    scanf("%s", p1.name);

    strcpy(p2.name, "RAM");
    p2.dob = 12;

    return 0;
}