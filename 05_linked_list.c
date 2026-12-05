#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *head = NULL;

struct node *getNode();
void insertAtFront();
void insertAtEnd();
void insertAtPosition();
void deleteFront();
void deleteEnd();
void deletePosition();
void search();
void display();

int main()
{
    int choice;
    printf("\n---- Singly Linked List ----\n");
    while (1)
    {
        printf("\n1. Insert at beginning\n");
        printf("2. Insert at end\n");
        printf("3. Insert at position\n");
        printf("4. Delete from beginning\n");
        printf("5. Delete from end\n");
        printf("6. Delete from position\n");
        printf("7. Search\n");
        printf("8. Display\n");
        printf("9. Exit\n");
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
            search();
            break;
        case 8:
            display();
            break;
        case 9:
            exit(0);
        default:
            printf("Wrong choice!\n");
        }
    }
    return 0;
}

struct node *getNode()
{
    struct node *newnode = (struct node *)malloc(sizeof(struct node));
    if (newnode == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    printf("Enter the data: ");
    scanf("%d", &newnode->data);
    newnode->next = NULL;
    return newnode;
}

void insertAtFront()
{
    struct node *newnode = getNode();
    if (newnode == NULL)
        return;
    newnode->next = head;
    head = newnode;
}

void insertAtEnd()
{
    struct node *newnode = getNode(), *current;
    if (newnode == NULL)
        return;
    if (head == NULL)
    {
        head = newnode;
        return;
    }
    current = head;
    while (current->next != NULL)
        current = current->next;
    current->next = newnode;
}

void insertAtPosition()
{
    int pos;
    struct node *newnode, *current;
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
    current = head;
    for (int i = 1; current != NULL && i < pos - 1; i++)
        current = current->next;
    if (current == NULL)
    {
        printf("Position out of range!\n");
        return;
    }
    newnode = getNode();
    if (newnode == NULL)
        return;
    newnode->next = current->next;
    current->next = newnode;
}

void deleteFront()
{
    struct node *temp;
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    temp = head;
    head = head->next;
    printf("Deleted element is %d\n", temp->data);
    free(temp);
}

void deleteEnd()
{
    struct node *current, *temp;
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    if (head->next == NULL)
    {
        printf("Deleted element is %d\n", head->data);
        free(head);
        head = NULL;
        return;
    }
    current = head;
    while (current->next->next != NULL)
        current = current->next;
    temp = current->next;
    current->next = NULL;
    printf("Deleted element is %d\n", temp->data);
    free(temp);
}

void deletePosition()
{
    int pos;
    struct node *current, *temp;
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
    if (pos == 1)
    {
        deleteFront();
        return;
    }
    current = head;
    for (int i = 1; current->next != NULL && i < pos - 1; i++)
        current = current->next;
    if (current->next == NULL)
    {
        printf("Position out of range!\n");
        return;
    }
    temp = current->next;
    current->next = temp->next;
    printf("Deleted element is %d\n", temp->data);
    free(temp);
}

void search()
{
    int key, pos = 1;
    struct node *current = head;
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    printf("Enter the element to search: ");
    scanf("%d", &key);
    while (current != NULL)
    {
        if (current->data == key)
        {
            printf("Yes, %d is present at position %d.\n", key, pos);
            return;
        }
        current = current->next;
        pos++;
    }
    printf("No, %d is not present in the list.\n", key);
}

void display()
{
    struct node *current = head;
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    printf("List: ");
    while (current != NULL)
    {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}
