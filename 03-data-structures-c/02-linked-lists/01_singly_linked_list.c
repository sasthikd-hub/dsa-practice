#include <stdio.h>
#include <stdlib.h>

/*1. Node — Self-referential structure using typedef.
2. createNode() — Dynamically allocate and initialize a node.
3. displayList() — Traverse and print the linked list.
4. insertBeginning() — Insert a node at the beginning.
5. freeList() — Release the entire linked list.*/

typedef struct Node{

    int data;
    struct Node *next;

}Node;

Node *createNode(int data){


    Node *temp = malloc(sizeof(Node));

    if(temp == NULL){
        return NULL;
    }

    temp->data = data;
    temp->next = NULL;

    return temp;

}

void displayList(Node *head){

    Node *temp = head;

    while(temp != NULL){

        printf("%d\n",temp->data);
        temp = temp->next;

    }

}

void freeList(Node *head){

    Node *temp = head;
   

    while(temp != NULL){
        
        Node *nextNode = temp->next;
        free(temp);
        temp = nextNode;

    }

}

Node *insertBeginning(Node *head,Node *newaddress){

    if(newaddress == NULL){
        return head;
    }

    newaddress->next = head;
    head = newaddress;

    return head;

}

Node *insertEnd(Node *head, Node *newaddress){

    // 1. Check allocation failure
    if(newaddress == NULL){
        return head;
    }

    // 2. Handle an empty list
    if(head == NULL){
        head = insertBeginning(head,newaddress);
        return head;
    }

    // 3. Create a temporary pointer
    Node *temp = head;

    // 4. Traverse to the last node
    while(temp->next != NULL){
        temp = temp->next;
    }

    // 5. Connect the last node to the new node
    temp->next = newaddress;

    // 6. Return head
    return head;
}

int main(void){

    Node *a = createNode(30);
    Node *b = createNode(20);
    Node *c = createNode(10);
    Node *d = createNode(5);

    Node *head = a;

    head = insertBeginning(head,b);
    head = insertBeginning(head,c);
    head = insertEnd(head,d);
    displayList(head);

    free(a);
    free(b);
    free(c);

    return 0;

}