#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *next;
    struct Node *prev;
} Node;

Node *head = NULL, *tail = NULL;

Node *getNode();
void insertAtFront();
void insertAtEnd();
void insertAtPosition();
void deleteFront();
void deleteEnd();
void deletePosition();
void display();

int main()
{
    int choice;
    printf("\n---- Doubly Linked List ----\n");
    while (1)
    {
        printf("\n1. Insert at beginning\n");
        printf("2. Insert at end\n");
        printf("3. Insert at position\n");
        printf("4. Delete from beginning\n");
        printf("5. Delete from end\n");
        printf("6. Delete from position\n");
        printf("7. Display\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            insertAtFront();
            break;
        case 2:
            insertAtEnd();
            break;
        case 3:
            insertAtPosition();
            break;
        case 4:
            deleteFront();
            break;
        case 5:
            deleteEnd();
            break;
        case 6:
            deletePosition();
            break;
        case 7:
            display();
            break;
        case 8:
            exit(0);
        default:
            printf("Wrong choice!\n");
        }
    }
    return 0;
}

Node *getNode()
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    printf("Enter the data: ");
    scanf("%d", &newNode->data);
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

void insertAtFront()
{
    Node *newNode = getNode();
    if (newNode == NULL)
        return;
    if (head == NULL)
        head = tail = newNode;
    else
    {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
}

void insertAtEnd()
{
    Node *newNode = getNode();
    if (newNode == NULL)
        return;
    if (head == NULL)
        head = tail = newNode;
    else
    {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

void insertAtPosition()
{
    int pos;
    Node *newNode, *temp;
    printf("Enter position: ");
    scanf("%d", &pos);
    if (pos < 1)
    {
        printf("Invalid position!\n");
        return;
    }
    if (pos == 1)
    {
        insertAtFront();
        return;
    }
    temp = head;
    for (int i = 1; temp != NULL && i < pos - 1; i++)
        temp = temp->next;
    if (temp == NULL)
    {
        printf("Position out of range!\n");
        return;
    }
    if (temp == tail)
    {
        insertAtEnd();
        return;
    }
    newNode = getNode();
    if (newNode == NULL)
        return;
    newNode->next = temp->next;
    newNode->prev = temp;
    temp->next->prev = newNode;
    temp->next = newNode;
}

void deleteFront()
{
    Node *temp;
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    temp = head;
    head = head->next;
    if (head != NULL)
        head->prev = NULL;
    else
        tail = NULL;
    printf("Deleted element is %d\n", temp->data);
    free(temp);
}

void deleteEnd()
{
    Node *temp;
    if (tail == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    temp = tail;
    tail = tail->prev;
    if (tail != NULL)
        tail->next = NULL;
    else
        head = NULL;
    printf("Deleted element is %d\n", temp->data);
    free(temp);
}

void deletePosition()
{
    int pos;
    Node *temp;
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    printf("Enter position: ");
    scanf("%d", &pos);
    if (pos < 1)
    {
        printf("Invalid position!\n");
        return;
    }
    temp = head;
    for (int i = 1; temp != NULL && i < pos; i++)
        temp = temp->next;
    if (temp == NULL)
    {
        printf("Position out of range!\n");
        return;
    }
    if (temp == head)
    {
        deleteFront();
        return;
    }
    if (temp == tail)
    {
        deleteEnd();
        return;
    }
    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    printf("Deleted element is %d\n", temp->data);
    free(temp);
}

void display()
{
    int choice;
    Node *temp;
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    printf("Display from\n1. Start\n2. End\nChoose: ");
    scanf("%d", &choice);
    if (choice == 1)
        for (temp = head; temp != NULL; temp = temp->next)
            printf("%d\t", temp->data);
    else if (choice == 2)
        for (temp = tail; temp != NULL; temp = temp->prev)
            printf("%d\t", temp->data);
    else
        printf("Invalid choice!");
    printf("\n");
}
