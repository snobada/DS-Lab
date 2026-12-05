#include <stdio.h>
#include <stdlib.h>
#define MAX 5

int cq[MAX];
int front = -1, rear = -1;

void enqueue();
void dequeue();
void display();

int main()
{
    int choice;
    printf("\n---- Circular Queue Using Array ----\n");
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
    if ((rear + 1) % MAX == front)
    {
        printf("Circular queue is full!\n");
        return;
    }
    printf("Enter the data to be added: ");
    scanf("%d", &value);
    if (front == -1)
        front = rear = 0;
    else
        rear = (rear + 1) % MAX;
    cq[rear] = value;
    printf("%d added to the queue.\n", value);
}

void dequeue()
{
    if (front == -1)
    {
        printf("Circular queue is empty!\n");
        return;
    }
    printf("The deleted element is %d\n", cq[front]);
    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % MAX;
}

void display()
{
    if (front == -1)
    {
        printf("Circular queue is empty!\n");
        return;
    }
    printf("Queue elements: ");
    int i = front;
    while (1)
    {
        printf("%d ", cq[i]);
        if (i == rear)
            break;
        i = (i + 1) % MAX;
    }
    printf("\n");
}
