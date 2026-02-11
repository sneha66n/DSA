#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 100

struct node {
    char word[20];
    char meaning[50];
    struct node *leftc, *rightc;
};

struct node *root = NULL;
struct node *root_copy = NULL;


struct node* queue[MAX];
int front = 0, rear = 0;

void insqueue(struct node *n) {
    if (rear < MAX) {
        queue[rear++] = n;
    } else {
        printf("Queue overflow!\n");
    }
}

struct node* delqueue() {
    if (front != rear) return queue[front++];
    return NULL;
}

int qempty() {
    return (front == rear);
}

// create
void create() {
    struct node *curr, *temp;
    int flag, choice = 1;
    char w[20], m[50];

    do {
        temp = root;
        flag = 0;
        curr = (struct node *)malloc(sizeof(struct node));
        if (curr == NULL) {
            printf("Memory allocation failed!\n");
            return;
        }
        printf("\nEnter word: ");
        scanf("%s", w);
        printf("Enter meaning: ");
        scanf("%s", m);
        strcpy(curr->word, w);
        strcpy(curr->meaning, m);
        curr->leftc = curr->rightc = NULL;

        if (root == NULL) {
            root = curr;
        } else {
            while (flag == 0) {
                if (strcmp(curr->word, temp->word) < 0) {
                    if (temp->leftc == NULL) {
                        temp->leftc = curr;
                        flag = 1;
                    } else
                        temp = temp->leftc;
                } else if (strcmp(curr->word, temp->word) > 0) {
                    if (temp->rightc == NULL) {
                        temp->rightc = curr;
                        flag = 1;
                    } else
                        temp = temp->rightc;
                } else {
                    printf("Duplicate word not allowed!\n");
                    free(curr);
                    flag = 1;
                }
            }
        }
        printf("Do you want to add more nodes? (1-Yes / 0-No): ");
        scanf("%d", &choice);
    } while (choice == 1);
}

// search(r)
int search_r(struct node *temp, char str[20]) {
    if (temp != NULL) {
        if (strcmp(str, temp->word) == 0)
            return 1;
        else if (strcmp(str, temp->word) < 0)
            return search_r(temp->leftc, str);
        else
            return search_r(temp->rightc, str);
    }
    return 0;
}

void search_recursive() {
    char str[20];
    int flag;
    printf("Enter word to search (Recursive): ");
    scanf("%s", str);
    flag = search_r(root, str);
    if (flag == 1)
        printf("Word '%s' found in dictionary.\n", str);
    else
        printf("Word '%s' not found.\n", str);
}

// SEARCH(non re)
void search_nr(struct node *root) {
    char str[20];
    printf("Enter word to search (Non-Recursive): ");
    scanf("%s", str);

    struct node *temp = root;
    int flag = 0;

    while (flag == 0 && temp != NULL) {
        if (strcmp(str, temp->word) == 0) {
            flag = 1;
            break;
        } else if (strcmp(str, temp->word) < 0)
            temp = temp->leftc;
        else
            temp = temp->rightc;
    }

    if (flag == 1)
        printf("Word '%s' found in dictionary.\n", str);
    else
        printf("Word '%s' not found.\n", str);
}
//delete
void deleteNode() {
    struct node *curr, *parent, *temp, *s;
    char key[20];
    printf("Enter word to delete: ");
    scanf("%19s", key);

    curr = NULL;
    parent = NULL;

    if (curr == NULL) {
        printf("Word not found!\n");
        return;
    }

    if (curr == root) { // deletion of root
        if (curr->rightc == NULL)
            root = curr->leftc;
        else if (curr->leftc == NULL)
            root = curr->rightc;
        else {
            temp = curr->leftc;
            root = curr->rightc;
            s = curr->rightc;
            while (s->leftc != NULL)
                s = s->leftc;
            s->leftc = temp;
        }
    } else { // deletion of non-root
        if (curr->leftc == NULL && curr->rightc == NULL) {
            if (parent->leftc == curr)
                parent->leftc = NULL;
            else
                parent->rightc = NULL;
        } else if (curr->leftc == NULL) {
            if (parent->leftc == curr)
                parent->leftc = curr->rightc;
            else
                parent->rightc = curr->rightc;
        } else if (curr->rightc == NULL) {
            if (parent->leftc == curr)
                parent->leftc = curr->leftc;
            else
                parent->rightc = curr->leftc;
        } else {
            s = curr->rightc;
            temp = curr->leftc;
            while (s->leftc != NULL)
                s = s->leftc;
            s->leftc = temp;
            if (parent->leftc == curr)
                parent->leftc = curr->rightc;
            else
                parent->rightc = curr->rightc;
        }
    }
    free(curr);
    printf("Word deleted successfully.\n");
}


// copy
struct node* copyTree_r(struct node *r) {
    if (!r) return NULL;
    struct node *temp = (struct node *)malloc(sizeof(struct node));
    if (temp == NULL) {
        printf("Memory allocation failed while copying tree!\n");
        return NULL;
    }
    strcpy(temp->word, r->word);
    strcpy(temp->meaning, r->meaning);
    temp->leftc = copyTree_r(r->leftc);
    temp->rightc = copyTree_r(r->rightc);
    return temp;
}

//  MIRROR (Recursive) 
void mirror_r(struct node *r) {
    if (!r) return;
    struct node *t = r->leftc;
    r->leftc = r->rightc;
    r->rightc = t;
    if (r->leftc) mirror_r(r->leftc);
    if (r->rightc) mirror_r(r->rightc);
}

//MIRROR (Non-Recursive)
void mirror_nr(struct node *r) {
    if (!r) return;
    front = rear = 0;
    insqueue(r);
    while (!qempty()) {
        struct node *temp = delqueue();
        if (temp == NULL) break;
        struct node *t = temp->leftc;
        temp->leftc = temp->rightc;
        temp->rightc = t;
        if (temp->leftc) insqueue(temp->leftc);
        if (temp->rightc) insqueue(temp->rightc);
    }
}

// display
void dispbfs(struct node *r) {
    if (!r) { printf("Tree is empty.\n"); return; }
    front = rear = 0;
    insqueue(r);
    printf("\nLevel-order display:\n");
    while (!qempty()) {
        struct node *temp = delqueue();
        if (temp == NULL) break;
        printf("%s : %s\n", temp->word, temp->meaning);
        if (temp->leftc) insqueue(temp->leftc);
        if (temp->rightc) insqueue(temp->rightc);
    }
}


int main() {
    int ch;
    while (1) {
        printf("\n----- MENU -----\n");
        printf("1. Create Dictionary\n");
        printf("2. Delete Keyword\n");
        printf("3. Copy Dictionary\n");
        printf("4. Mirror Dictionary (Recursive)\n");
        printf("5. Mirror Dictionary (Non-Recursive)\n");
        printf("6. Display Dictionary \n");
        printf("7. Search (Recursive)\n");
        printf("8. Search (Non-Recursive)\n");
        printf("9. Exit\n");
        printf("Enter choice: ");
        if (scanf("%d", &ch) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (ch) {
            case 1: create(); break;
            case 2: deleteNode(); break;
            case 3:
                root_copy = copyTree_r(root);
                printf("Tree copied (Recursive).\n");
                break;
            case 4:
                mirror_r(root);
                printf("Mirror created (Recursive).\n");
                dispbfs(root);
                break;
            case 5:
                mirror_nr(root);
                printf("Mirror created (Non-Recursive BFS).\n");
                dispbfs(root);
                break;
            case 6: dispbfs(root); break;
            case 7: search_recursive(); break;
            case 8: search_nr(root); break;
            case 9:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;

}
