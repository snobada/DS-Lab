#include <stdio.h>
#include <stdlib.h>

enum { INORDER = 4, PREORDER = 5, POSTORDER = 6 };

typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

Node *insert(Node *root, int key)
{
    if (root == NULL) {
        Node *node = malloc(sizeof *node);
        if (node != NULL)
            *node = (Node){key, NULL, NULL};
        else
            puts("Memory allocation failed");
        return node;
    }
    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    return root;
}

Node *delete(Node *root, int key)
{
    if (root == NULL) return NULL;
    if (key < root->key) {
        root->left = delete(root->left, key);
    } else if (key > root->key) {
        root->right = delete(root->right, key);
    } else if (root->left == NULL || root->right == NULL) {
        Node *child = root->left ? root->left : root->right;
        free(root);
        return child;
    } else {
        Node *next = root->right;
        while (next->left != NULL) next = next->left;
        root->key = next->key;
        root->right = delete(root->right, next->key);
    }
    return root;
}

int search(Node *root, int key)
{
    if (root == NULL || root->key == key) return root != NULL;
    return search(key < root->key ? root->left : root->right, key);
}

void traverse(Node *root, int order)
{
    if (root == NULL) return;
    if (order == PREORDER) printf("%d ", root->key);
    traverse(root->left, order);
    if (order == INORDER) printf("%d ", root->key);
    traverse(root->right, order);
    if (order == POSTORDER) printf("%d ", root->key);
}

void clear(Node *root)
{
    if (root == NULL) return;
    clear(root->left);
    clear(root->right);
    free(root);
}

int main(void)
{
    Node *root = NULL;
    int choice, key = 0;

    puts("1.Insert 2.Delete 3.Search");
    puts("4.Inorder 5.Preorder 6.Postorder 7.Exit");
    while (1) {
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1 || choice == 7) break;
        if (choice >= 1 && choice <= 3) {
            printf("Enter value: ");
            if (scanf("%d", &key) != 1) break;
        }
        switch (choice) {
        case 1: root = insert(root, key); break;
        case 2: root = delete(root, key); break;
        case 3: puts(search(root, key) ? "Found" : "Not found"); break;
        case 4:
        case 5:
        case 6:
            if (root == NULL) puts("Tree is empty");
            else {
                traverse(root, choice);
                puts("");
            }
            break;
        default: puts("Invalid choice");
        }
    }
    clear(root);
    return 0;
}
