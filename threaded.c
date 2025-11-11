#include <stdio.h>
#include <stdlib.h>

struct tbtnode {
    char data;
    int rbit, lbit;
    struct tbtnode *rightc;
    struct tbtnode *leftc;
};

struct tbtnode *inordersucc(struct tbtnode *temp);
void inorder(struct tbtnode *head);
void preorder(struct tbtnode *head);
void create(struct tbtnode *head);

void create(struct tbtnode *head) {
    struct tbtnode *root, *temp, *curr;
    char ch1, ch2;

    root = (struct tbtnode *)malloc(sizeof(struct tbtnode));
    printf("Enter root data: ");
    scanf(" %c", &root->data);

    head->lbit = 1;
    root->leftc = root->rightc = head;
    root->lbit = root->rbit = 0;
    head->leftc = root;

    do {
        int flag = 0;
        temp = root;
        curr = (struct tbtnode *)malloc(sizeof(struct tbtnode));

        printf("Enter data for new node: ");
        scanf(" %c", &curr->data);
        curr->lbit = curr->rbit = 0;

        while (flag == 0) {
            printf("Enter direction (l/r): ");
            scanf(" %c", &ch1);

            switch (ch1) {
                case 'l':
                    if (temp->lbit == 0) {
                        curr->rightc = temp;
                        curr->leftc = temp->leftc;
                        temp->leftc = curr;
                        temp->lbit = 1;
                        flag = 1;
                    } else
                        temp = temp->leftc;
                    break;

                case 'r':
                    if (temp->rbit == 0) {
                        curr->leftc = temp;
                        curr->rightc = temp->rightc;
                        temp->rightc = curr;
                        temp->rbit = 1;
                        flag = 1;
                    } else
                        temp = temp->rightc;
                    break;

                default:
                    printf("Invalid choice.\n");
                    break;
            }
        }

        printf("Add more nodes? (y/n): ");
        scanf(" %c", &ch2);
    } while (ch2 == 'y' || ch2 == 'Y');
}

void inorder(struct tbtnode *head) {
    struct tbtnode *temp;
    temp = head;
    while (1) {
        temp = inordersucc(temp);
        if (temp == head)
            break;
        printf("%c ", temp->data);
    }
}

struct tbtnode *inordersucc(struct tbtnode *temp) {
    struct tbtnode *x = temp->rightc;
    if (temp->rbit == 1) {
        while (x->lbit == 1)
            x = x->leftc;
    }
    return x;
}

void preorder(struct tbtnode *head) {
    struct tbtnode *temp;
    temp = head->leftc;
    while (temp != head) {
        printf("%c ", temp->data);
        while (temp->lbit != 0) {
            temp = temp->leftc;
            printf("%c ", temp->data);
        }
        while (temp->rbit == 0)
            temp = temp->rightc;
        temp = temp->rightc;
    }
}

int main() {
    struct tbtnode *head;
    int choice;

    head = (struct tbtnode *)malloc(sizeof(struct tbtnode));
    head->rbit = 1;
    head->lbit = 0;
    head->leftc = head->rightc = head;

    while (1) {
        printf("\nEnter your choice:\n");
        printf("1. Create\n");
        printf("2. Inorder Traversal\n");
        printf("3. Preorder Traversal\n");
        printf("4. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                create(head);
                break;

            case 2:
                printf("Inorder Traversal: ");
                inorder(head);
                printf("\n");
                break;

            case 3:
                printf("Preorder Traversal: ");
                preorder(head);
                printf("\n");
                break;

            case 4:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}