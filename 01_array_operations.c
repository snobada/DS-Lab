#include <stdio.h>
#include <stdlib.h>
#define MAX 100

int arr[MAX];
int size = 0;

void insert();
void delete();
void display();
void search();

int main()
{
    int choice;
    printf("\n---- Array Operations ----\n");
    while (1)
    {
        printf("\n-Operations-\n");
        printf("1. Insert\n2. Delete\n3. Display\n4. Search\n5. Exit\n");
        printf("Select an operation: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            insert();
            break;
        case 2:
            delete();
            break;
        case 3:
            display();
            break;
        case 4:
            search();
            break;
        case 5:
            exit(0);
        default:
            printf("Enter a valid choice!\n");
        }
    }
    return 0;
}

void insert()
{
    int num, pos;
    if (size == MAX)
    {
        printf("Array is full!\n");
        return;
    }
    printf("Enter element to be inserted: ");
    scanf("%d", &num);
    printf("Enter position: ");
    scanf("%d", &pos);
    if (pos < 1 || pos > size + 1)
    {
        printf("Invalid position!\n");
        return;
    }
    pos--;
    for (int i = size; i > pos; i--)
        arr[i] = arr[i - 1];
    arr[pos] = num;
    size++;
    printf("Element inserted successfully.\n");
}

void delete()
{
    int pos;
    if (size == 0)
    {
        printf("Array is empty!\n");
        return;
    }
    printf("Enter position of element to delete: ");
    scanf("%d", &pos);
    if (pos < 1 || pos > size)
    {
        printf("Invalid position!\n");
        return;
    }
    pos--;
    printf("Element deleted is %d\n", arr[pos]);
    for (int i = pos; i < size - 1; i++)
        arr[i] = arr[i + 1];
    size--;
}

void display()
{
    if (size == 0)
    {
        printf("Array is empty!\n");
        return;
    }
    printf("The elements are: ");
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void search()
{
    int num, found = 0;
    printf("Enter element to search: ");
    scanf("%d", &num);
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == num)
        {
            printf("Element %d found at position %d.\n", num, i + 1);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Element %d not found in the array.\n", num);
}
