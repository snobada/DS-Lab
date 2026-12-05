#include <stdio.h>
#include <stdlib.h>
#define MAX 32

int n;
int A[MAX], B[MAX], C[MAX];

void readSet(int s[], char name);
void displaySet(int s[], char name);
void setUnion(int a[], int b[], int c[]);
void setIntersection(int a[], int b[], int c[]);
void setDifference(int a[], int b[], int c[]);
void setComplement(int a[], int c[]);
void checkMember();

int main()
{
    int choice;
    printf("\n---- Set Operations Using Bit String ----\n");
    printf("Enter size of universal set (max %d): ", MAX);
    scanf("%d", &n);
    if (n < 1 || n > MAX)
    {
        printf("Invalid size!\n");
        return 1;
    }
    printf("Universal set U = {1, 2, ..., %d}\n", n);
    readSet(A, 'A');
    readSet(B, 'B');
    while (1)
    {
        printf("\n1. Display sets A and B (bit strings)\n");
        printf("2. Union (A U B)\n");
        printf("3. Intersection (A n B)\n");
        printf("4. Difference (A - B)\n");
        printf("5. Complement of A\n");
        printf("6. Check membership\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            displaySet(A, 'A');
            displaySet(B, 'B');
            break;
        case 2:
            setUnion(A, B, C);
            displaySet(C, 'C');
            break;
        case 3:
            setIntersection(A, B, C);
            displaySet(C, 'C');
            break;
        case 4:
            setDifference(A, B, C);
            displaySet(C, 'C');
            break;
        case 5:
            setComplement(A, C);
            displaySet(C, 'C');
            break;
        case 6:
            checkMember();
            break;
        case 7:
            exit(0);
        default:
            printf("Wrong choice!\n");
        }
    }
    return 0;
}

void readSet(int s[], char name)
{
    int m, x;
    for (int i = 0; i < n; i++)
        s[i] = 0;
    printf("Enter the number of elements in set %c: ", name);
    scanf("%d", &m);
    printf("Enter the elements of set %c: ", name);
    for (int i = 0; i < m; i++)
    {
        scanf("%d", &x);
        if (x < 1 || x > n)
            printf("%d is not in the universal set, ignored.\n", x);
        else
            s[x - 1] = 1;
    }
}

void displaySet(int s[], char name)
{
    printf("Set %c bit string: ", name);
    for (int i = 0; i < n; i++)
        printf("%d", s[i]);
    printf("\nSet %c = { ", name);
    for (int i = 0; i < n; i++)
        if (s[i])
            printf("%d ", i + 1);
    printf("}\n");
}

void setUnion(int a[], int b[], int c[])
{
    for (int i = 0; i < n; i++)
        c[i] = a[i] | b[i];
}

void setIntersection(int a[], int b[], int c[])
{
    for (int i = 0; i < n; i++)
        c[i] = a[i] & b[i];
}

void setDifference(int a[], int b[], int c[])
{
    for (int i = 0; i < n; i++)
        c[i] = a[i] & !b[i];
}

void setComplement(int a[], int c[])
{
    for (int i = 0; i < n; i++)
        c[i] = !a[i];
}

void checkMember()
{
    int x;
    char name;
    printf("Enter the set (A or B): ");
    scanf(" %c", &name);
    printf("Enter the element: ");
    scanf("%d", &x);
    if (x < 1 || x > n)
    {
        printf("%d is not in the universal set.\n", x);
        return;
    }
    int *s = (name == 'A' || name == 'a') ? A : B;
    if (s[x - 1])
        printf("%d is a member of the set.\n", x);
    else
        printf("%d is not a member of the set.\n", x);
}
