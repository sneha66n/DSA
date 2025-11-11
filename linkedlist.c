#include <stdio.h>
#include <stdlib.h>  // For malloc

struct node {
    int prn;             
    char name[20];
    char designation[20];
    char club[20];
    struct node *next;
};

struct node *head;
struct node *head2;


// Create linked list
void create(struct node* head) {
    struct node *temp = head;
    struct node *current;
    char choice;
    do {
        current = (struct node*)malloc(sizeof(struct node));
        if (current == NULL) {
            printf("Memory allocation failed.\n");
            return;
        }
        printf("Enter prn: ");
        scanf("%d", &current->prn);
        printf("Enter name: ");
        scanf("%s", current->name);
        printf("Enter designation: ");
        scanf("%s", current->designation);
        printf("Enter club: ");
        scanf("%s", current->club);

        current->next = NULL;
        temp->next = current;
        temp = current;

        printf("Do you want to continue? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y');
}
// Display list
void display(struct node *head) {
    if (head->next == NULL)
        printf("List is empty\n");
    else {
        struct node *current = head->next;
        int i = 1;
        while (current != NULL) {
            /*printf("Node %d:\n", i);
            printf("PRN: %d\n", current->prn);
            printf("Name: %s\n", current->name);
            printf("Designation: %s\n", current->designation);
            printf("Club: %s\n\n", current->club);
            current = current->next;*/
            
printf("Node: %d | PRN:%d | Name:%s | Designation:%s | Club:%s", 
       i, current->prn, current->name, current->designation, current->club);
current = current->next;
        }
    }
}

// Length of list
int length(struct node *head) {
    struct node *curr = head->next;
    int i = 0;
    while (curr != NULL) {
        i++;
        curr = curr->next;
    }
    return i;
}

// Insert at position
void Insertpos(struct node *head) {
    int pos, i = 1;
    struct node *curr = head;
    struct node *nnode = (struct node*)malloc(sizeof(struct node));

    if (nnode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    printf("Enter prn: ");
    scanf("%d", &nnode->prn);
    printf("Enter name: ");
    scanf("%s", nnode->name);
    printf("Enter designation: ");
    scanf("%s", nnode->designation);
    printf("Enter club: ");
    scanf("%s", nnode->club);

    printf("Enter position: ");
    scanf("%d", &pos);

    int k = length(head);

    if (pos > k + 1) {
        printf("Data can't be inserted\n");
        free(nnode);
    } else {
        while (curr != NULL && i < pos) {
            i++;
            curr = curr->next;
        }
        nnode->next = curr->next;
        curr->next = nnode;
    }
}

// Delete at position
void delpos(struct node *head) {
    int pos, ctr = 1;
    struct node *prev = head;
    struct node *curr = head->next;
    struct node *temp;

    printf("Enter position to delete: ");
    scanf("%d", &pos);

    int k = length(head);

    if (pos > k) {
        printf("Data can't be deleted\n");
    } else {
        while (ctr < pos && curr != NULL) {
            ctr++;
            prev = curr;
            curr = curr->next;
        }
        if (curr != NULL) {
            temp = curr;
            prev->next = curr->next;
            curr->next = NULL;
            free(temp);
        }
    }
}

// Reverse list
void reverse(struct node *head) {
    struct node *prev = NULL, *curr = head->next, *future;
    while (curr != NULL) {
        future = curr->next;
        curr->next = prev;
        prev = curr;
        curr = future;
    }
    head->next = prev;
}

// Simple bubble sort by PRN
void sort(struct node *head) {
    int len = length(head);
    for (int i = 1; i <= len - 1; i++) {
        struct node *prev = head;
        struct node *curr = head->next;
        for (int j = 0; j < len - i; j++) {
            struct node *temp = curr->next;
            if (curr->prn > temp->prn) {
                prev->next = temp;
                curr->next = temp->next;
                temp->next = curr;
                prev = temp;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }
    }
}

// Merge two lists
void merge(struct node *head, struct node *head2) {
    struct node *curr1 = head->next;
    struct node *curr2 = head2->next;
    struct node *temp;
    int flag;

    if (curr1->prn < curr2->prn) {
        temp = head;
        flag = 1;
    } else {
        temp = head2;
        flag = 0;
    }

    while (curr1 != NULL && curr2 != NULL) {
        if (curr1->prn < curr2->prn) {
            temp->next = curr1;
            temp = curr1;
            curr1 = curr1->next;
        } else {
            temp->next = curr2;
            temp = curr2;
            curr2 = curr2->next;
        }
    }
    if (curr1 == NULL)
        temp->next = curr2;
    if (curr2 == NULL)
        temp->next = curr1;

    if (flag == 1)
        display(head);
    else
        display(head2);
}

int main() {
    head = (struct node*)malloc(sizeof(struct node));
    head->next = NULL;
    head2 = (struct node*)malloc(sizeof(struct node));
    head2->next = NULL;

    int choice;

    while (1) {
        printf("\nMenu:\n");
        printf("1. Create a list\n");
        printf("2. Display the list\n");
        printf("3. Insert at position\n");
        printf("4. Delete at position\n");
        printf("5. Reverse the list\n");
        printf("6. Sort the list\n");
        printf("7. create list 2\n");
        printf("8. Merge\n");
        printf("9. Exit\n");
        
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create(head);
                break;
            case 2:
                display(head);
                break;
            case 3:
                Insertpos(head);
                break;
            case 4:
                delpos(head);
                break;
            case 5:
                reverse(head);
                break;
            case 6:
                sort(head);
                break;
            case 7:
            	create(head2);
                break;
            case 8:
            	merge(head, head2);
            	break;
            case 9:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice. Try again!\n");
        }
    }
    return 0;
}