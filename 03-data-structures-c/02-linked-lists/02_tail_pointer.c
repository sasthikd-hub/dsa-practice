#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *createNode(int data) {
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        return NULL;
    }
    node->data = data;
    node->next = NULL;
    return node;
}

void freeList(Node *head) {
    while (head != NULL) {
        Node *nextNode = head->next;
        free(head);
        head = nextNode;
    }
}

int main(void) {
    Node *head = NULL;
    Node *tail = NULL;
    int values[] = {10, 20, 30, 40};

    // Trace head and tail after each insertion.
    for (size_t i = 0; i < sizeof values / sizeof values[0]; i++) {
        Node *newNode = createNode(values[i]);
        if (newNode == NULL) {
            freeList(head);
            return EXIT_FAILURE;
        }

        // Each append takes O(1) pointer operations.
        if (head == NULL) {
            head = newNode;
        } else {
            tail->next = newNode;
        }
        tail = newNode;

        printf("Head = %d, Tail = %d\n", head->data, tail->data);
    }

    // Displaying the whole list still takes O(n) time.
    for (Node *temp = head; temp != NULL; temp = temp->next) {
        printf("%d -> ", temp->data);
    }
    printf("NULL\n");

    freeList(head);
    return 0;
}
