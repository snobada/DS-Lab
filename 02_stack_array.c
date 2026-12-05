#include <stdio.h>
#include <stdlib.h>
#define MAX 5

int stack[MAX];
int top = -1;

void push();
void pop();
void peek();
void display();

int main()
{
    int choice;
    printf("\n---- Stack Using Array ----\n");
    while (1)
    {
        printf("\n-Operations-\n");
        printf("1. Push\n2. Pop\n3. Peek\n4. Display\n5. Exit\n");
        printf("Select an operation: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            push();
            break;
        case 2:
            pop();
            break;
        case 3:
            peek();
            break;
        case 4:
            display();
            break;
        case 5:
            printf("Exiting program. Goodbye!\n");
            exit(0);
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

void push()
{
    int value;
    if (top == MAX - 1)
    {
        printf("Stack overflow!\n");
        return;
    }
    printf("Enter element to push: ");
    scanf("%d", &value);
    stack[++top] = value;
    printf("%d pushed onto the stack.\n", value);
}

void pop()
{
    if (top == -1)
    {
        printf("Stack underflow! Stack is empty.\n");
        return;
    }
    printf("The popped element is: %d\n", stack[top--]);
}

void peek()
{
    if (top == -1)
    {
        printf("Stack is empty!\n");
        return;
    }
    printf("The top element is: %d\n", stack[top]);
}

void display()
{
    if (top == -1)
    {
        printf("Stack is empty!\n");
        return;
    }
    printf("Stack elements (top to bottom): ");
    for (int i = top; i >= 0; i--)
        printf("%d ", stack[i]);
    printf("\n");
}
