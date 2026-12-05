#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int data;
    struct node *next;
} node;

node *head = NULL;

node *getNode();
void insatbeg();
void insatend();
void insatpos();
void delbeg();
void delend();
void delpos();
void display();

int main()
{
    int choice;
    printf("\n---- Circular Linked List ----\n");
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
            insatbeg();
            break;
        case 2:
            insatend();
            break;
        case 3:
            insatpos();
            break;
        case 4:
            delbeg();
            break;
        case 5:
            delend();
            break;
        case 6:
            delpos();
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

node *getNode()
{
    node *newnode = (node *)malloc(sizeof(node));
    if (newnode == NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    printf("Enter the data: ");
    scanf("%d", &newnode->data);
    newnode->next = newnode;
    return newnode;
}

void insatbeg()
{
    node *newnode = getNode(), *last;
    if (newnode == NULL)
        return;
    if (head == NULL)
    {
        head = newnode;
        return;
    }
    last = head;
    while (last->next != head)
        last = last->next;
    newnode->next = head;
    last->next = newnode;
    head = newnode;
}

void insatend()
{
    node *newnode = getNode(), *last;
    if (newnode == NULL)
        return;
    if (head == NULL)
    {
        head = newnode;
        return;
    }
    last = head;
    while (last->next != head)
        last = last->next;
    last->next = newnode;
    newnode->next = head;
}

void insatpos()
{
    int pos, i;
    node *newnode, *current;
    printf("Enter position: ");
    scanf("%d", &pos);
    if (pos < 1)
    {
        printf("Invalid position!\n");
        return;
    }
    if (pos == 1 || head == NULL)
    {
        insatbeg();
        return;
    }
    current = head;
    for (i = 1; current->next != head && i < pos - 1; i++)
        current = current->next;
    if (i < pos - 1)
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

void delbeg()
{
    node *temp, *last;
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    temp = head;
    printf("Deleted element is %d\n", temp->data);
    if (head->next == head)
        head = NULL;
    else
    {
        last = head;
        while (last->next != head)
            last = last->next;
        head = head->next;
        last->next = head;
    }
    free(temp);
}

void delend()
{
    node *current, *temp;
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    if (head->next == head)
    {
        printf("Deleted element is %d\n", head->data);
        free(head);
        head = NULL;
        return;
    }
    current = head;
    while (current->next->next != head)
        current = current->next;
    temp = current->next;
    current->next = head;
    printf("Deleted element is %d\n", temp->data);
    free(temp);
}

void delpos()
{
    int pos, i;
    node *current, *temp;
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
        delbeg();
        return;
    }
    current = head;
    for (i = 1; current->next != head && i < pos - 1; i++)
        current = current->next;
    if (current->next == head)
    {
        printf("Position out of range!\n");
        return;
    }
    temp = current->next;
    current->next = temp->next;
    printf("Deleted element is %d\n", temp->data);
    free(temp);
}

void display()
{
    node *current = head;
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }
    printf("List: ");
    do
    {
        printf("%d -> ", current->data);
        current = current->next;
    } while (current != head);
    printf("(back to head)\n");
}
