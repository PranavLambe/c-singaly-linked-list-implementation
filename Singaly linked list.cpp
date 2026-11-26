#include <stdio.h>
#include <stdlib.h>

// 1. Define the structure of a node
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Create a new node dynamically
Node *create_node(int value) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    new_node->data = value;
    new_node->next = NULL;
    return new_node;
}

// Insert at the beginning of the list
void insert_front(Node **head, int value) {
    Node *new_node = create_node(value);
    new_node->next = *head;
    *head = new_node;
}

// Insert at the end of the list
void insert_end(Node **head, int value) {
    Node *new_node = create_node(value);
    if (*head == NULL) {
        *head = new_node;
        return;
    }

    Node *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
}

// Delete the first node matching a given value
void delete_value(Node **head, int value) {
    if (*head == NULL) {
        return;
    }

    Node *temp = *head;
    if (temp->data == value) {
        *head = temp->next;
        free(temp);
        return;
    }

    while (temp->next != NULL && temp->next->data != value) {
        temp = temp->next;
    }

    if (temp->next != NULL) {
        Node *to_delete = temp->next;
        temp->next = to_delete->next;
        free(to_delete);
    }
}

// Print all elements in the list
void display(Node *head) {
    Node *current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

// Free all nodes to prevent memory leaks
void free_list(Node **head) {
    Node *current = *head;
    while (current != NULL) {
        Node *next_node = current->next;
        free(current);
        current = next_node;
    }
    *head = NULL;
}

int main(void) {
    Node *head = NULL;

    insert_end(&head, 10);
    insert_end(&head, 20);
    insert_front(&head, 5);
    display(head); // Output: 5 -> 10 -> 20 -> NULL

    delete_value(&head, 10);
    display(head); // Output: 5 -> 20 -> NULL

    free_list(&head);
    return 0;
}