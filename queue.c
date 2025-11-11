#include <stdio.h>
#define SIZE 5

int queue[SIZE];
int front = -1, rear = -1;

int isFull() {
    return (rear == SIZE - 1);
}

int isEmpty() {
    return (rear == front);
}

void AddQ(int elem) {
    if (isFull()) {
        printf("Queue is full\n");
    } else {
        rear++;
        queue[rear] = elem;
        printf("Added %d to queue\n", elem);
    }
}

int Del() {
    if (isEmpty()) {
        printf("Queue is empty\n");
        return -1;
    } else {
        front++;
        return queue[front];
    }
}

void Display() {
    if (isEmpty()) {
        printf("Queue is empty\n");
    } else {
        printf("Current queue: ");
        for (int i = front + 1; i <= rear; i++) {
            printf("%d ", queue[i]);
        }
        printf("\n");
    }
}

void menu() {
    int choice, elem;

    printf("\n--- Queue Operations Menu ---\n");
    printf("1. Add element to queue\n");
    printf("2. Delete element from queue\n");
    printf("3. Display queue\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter element to add: ");
            scanf("%d", &elem);
            AddQ(elem);
            menu();  
            break;
        case 2:
            elem = Del();
            if (elem != -1)
                printf("Removed %d from queue\n", elem);
            menu();
            break;
        case 3:
            Display();
            menu();
            break;
        case 4:
            printf("Exiting program.\n");
            return;
        default:
            printf("Invalid choice. Please try again.\n");
            menu();
    }
}

int main() {
    menu();
    return 0;
}