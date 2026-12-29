#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
}Node;

void displayList(Node *head) {

    Node *temp = head;

    while(temp != NULL){

        printf("%d -> ",temp->data);
        temp = temp->next;

    }

    printf("NULL\n");

}

Node *createNode(int value) {

    Node *p = malloc(sizeof(Node));

    if(p == NULL){
        printf("Allocation unsuccessful!\n");
        return NULL;
    }

    p->data = value;
    p->next = NULL;

    return p;

}

void freeList(Node *head) {

    Node *temp = head;

    while (temp != NULL) {

        Node *nextNode = temp->next;

        free(temp);

        temp = nextNode;
    }
}

Node *insertBeginning(Node *head, int value) {

    Node *newnode = createNode(value);

    if(newnode == NULL){
        return head;
    }

    newnode->next = head;
    head = newnode;

    return head;

}

int countNodes(Node *head){

    int count = 0;

    Node *temp = head;

    while(temp != NULL){
        count++;
        temp = temp->next;
    }

    return count;
}

int main(void) {

    Node a = {10, NULL};
    Node b = {20, NULL};
    Node c = {30, NULL};

    a.next = &b;

    b.next = &c;

    Node *head1 = &a;

    printf("%d\n",head1->data);
    printf("%d\n",head1->next->data);
    printf("%d\n",head1->next->next->data);

    printf("Printing using LINKED LIST TRAVERSAL\n");
    displayList(head1);

    Node *first = createNode(10);
    Node *second = createNode(20);
    Node *third = createNode(30);

    if(first == NULL || second == NULL || third == NULL){
        printf("Allocation not successful!\n");
        free(first);
        free(second);
        free(third);
        return 1;

    }

    first->next = second;

    second->next = third;

    Node *head2 = first;

    displayList(head2);

    printf("Number of nodes: %d",countNodes(head2));

    free(first);
    free(second);
    free(third);

    return 0;
}