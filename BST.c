#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char data[10];
    struct Node *Lchild;
    struct Node *Rchild;
};

typedef struct Node TreeNode;

#define STACK_SIZE 100
TreeNode *stack[STACK_SIZE];
int top = -1;

int isStackEmpty() {
    return top == -1;
}

void push(TreeNode *node) {
    if (top == STACK_SIZE - 1) {
        printf("Stack overflow\n");
        return;
    }
    stack[++top] = node;
}

TreeNode *pop() {
    if (isStackEmpty()) {
        printf("Stack underflow\n");
        return NULL;
    }
    TreeNode *node = stack[top--];
    return node;
}

    TreeNode* create() {
    TreeNode *root = NULL;
    char choice;
    char data[10];

    do {
        TreeNode *curr = (TreeNode *)malloc(sizeof(TreeNode));
        if (curr == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        curr->Lchild = NULL;
        curr->Rchild = NULL;

        printf("Enter data for the node: ");
        scanf("%s", curr->data);

        if (root == NULL) {
            root = curr;
        } else {
            TreeNode *temp = root;
            int flag = 0;

            while (flag == 0) {
                char ch;
                printf("Insert to left or right of node %s? (l/r): ", temp->data);
                scanf(" %c", &ch);

                if (ch == 'l' || ch == 'L') {
                    if (temp->Lchild == NULL) {
                        temp->Lchild = curr;
                        flag = 1;
                    } else {
                        temp = temp->Lchild;
                    }
                } else if (ch == 'r' || ch == 'R') {
                    if (temp->Rchild == NULL) {
                        temp->Rchild = curr;
                        flag = 1;
                    } else {
                        temp = temp->Rchild;
                    }
                } else {
                    printf("Invalid choice, enter 'l' or 'r'\n");
                }
            }
        }

        printf("Do you want to add more nodes? (y/n): ");
        scanf(" %c", &choice);

    } while (choice == 'y' || choice == 'Y');

    return root;
}


void inorder(TreeNode *temp) {
    if (temp != NULL) {
        inorder(temp->Lchild);
        printf("%s ", temp->data);
        inorder(temp->Rchild);
    }
}

void inorder_nonrec(TreeNode* root) {
    TreeNode *temp = root;
    top = -1;

    while (1) {
        while (temp != NULL) {
            push(temp);
            temp = temp->Lchild;
        }

        if (isStackEmpty()) {
            break;
        }

        temp = pop();
        printf("%s ", temp->data);
        temp = temp->Rchild;
    }
}

void preorder(TreeNode *temp) {
    if (temp != NULL) {
        printf("%s ", temp->data);
        preorder(temp->Lchild);
        preorder(temp->Rchild);
    }
}

void preorder_nonrec(TreeNode* root) {
    TreeNode *temp = root;
    top = -1;

    while (1) {
        while (temp != NULL) {
            printf("%s ", temp->data);
            push(temp);
            temp = temp->Lchild;
        }

        if (isStackEmpty()) {
            break;
        }

        temp = pop();
        temp = temp->Rchild;
    }
}

void postorder(TreeNode *temp) {
    if (temp != NULL) {
        postorder(temp->Lchild);
        postorder(temp->Rchild);
        printf("%s ", temp->data);
    }
}

void postorder_nonrec(TreeNode* root) {
    TreeNode *temp = root;
    TreeNode *lastVisited = NULL;
    top = -1;

    while (1) {
        while (temp != NULL) {
            push(temp);
            temp = temp->Lchild;
        }

        if (isStackEmpty()) {
            break;
        }

        TreeNode *peekNode = stack[top];

        if (peekNode->Rchild == NULL || peekNode->Rchild == lastVisited) {
            temp = pop();
            printf("%s ", temp->data);
            lastVisited = temp;
            temp = NULL;
        } else {
            temp = peekNode->Rchild;
        }
    }
}

int main() {
    TreeNode *root = NULL;
    int choice;

    while (1) {
        printf("\n--- Binary Tree Menu ---\n");
        printf("1. Create Tree\n");
        printf("2. Inorder Traversal\n");
        printf("3. Preorder Traversal\n");
        printf("4. Postorder Traversal\n");
        printf("5. NonRecursive Inorder Traversal\n");
        printf("6. NonRecursive Preorder Traversal\n");
        printf("7. NonRecursive Postorder Traversal\n");
        printf("8. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                root = create();
                break;
            case 2:
                inorder(root);
                printf("\n");
                break;
            case 3:
                preorder(root);
                printf("\n");
                break;
            case 4:
                postorder(root);
                printf("\n");
                break;
            case 5:
                inorder_nonrec(root);
                printf("\n");
                break;
            case 6:
                preorder_nonrec(root);
                printf("\n");
                break;
            case 7:
                postorder_nonrec(root);
                printf("\n");
                break;
            case 8:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}