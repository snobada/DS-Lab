#include <stdio.h>
#include <stdlib.h>
#define MAX 5

int queue[MAX];
int front = 0, rear = -1;

void enqueue();
void dequeue();
void display();

int main()
{
    int choice;
    printf("\n---- Queue Using Array ----\n");
    while (1)
    {
        printf("\n-Operations-\n");
        printf("1. Enqueue\n2. Dequeue\n3. Display\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            enqueue();
            break;
        case 2:
            dequeue();
            break;
        case 3:
            display();
            break;
        case 4:
            printf("Exiting program. Goodbye!\n");
            exit(0);
        default:
            printf("Wrong choice!\n");
        }
    }
    return 0;
}

void enqueue()
{
    int value;
    if (rear == MAX - 1)
    {
        printf("Queue is full!\n");
        return;
    }
    printf("Enter the data to be added: ");
    scanf("%d", &value);
    queue[++rear] = value;
    printf("%d added to the queue.\n", value);
}

void dequeue()
{
    if (front > rear)
    {
        printf("Queue is empty!\n");
        return;
    }
    printf("The deleted element is %d\n", queue[front++]);
    if (front > rear)
    {
        front = 0;
        rear = -1;
    }
}

void display()
{
    if (front > rear)
    {
        printf("Queue is empty!\n");
        return;
    }
    printf("Queue elements: ");
    for (int i = front; i <= rear; i++)
        printf("%d ", queue[i]);
    printf("\n");
}
