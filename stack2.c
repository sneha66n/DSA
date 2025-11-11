#include <stdio.h>
#include <string.h>  

#define MAXSIZE 100

char stack[30][30];
int top = -1;
char Exp[MAXSIZE] = "";

void enterexp()
{
    printf("Enter expression: ");
    scanf(" %[^\n]", Exp); 
}

int isFull() 
{
    if(top == MAXSIZE - 1)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int isEmpty() 
{
    if(top == -1)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void push(char str[MAXSIZE])
{
    if (isFull()) 
    {
        printf("Stack is full.\n");
    } 
    else 
    {
        strcpy(stack[++top], str);
    }
}

void pop(char str[20])  
{
    if (isEmpty()) 
    {
        printf("Stack is empty.\n"); 
    } 
    else 
    {
        strcpy(str,stack[top]);
        top--;
    }
}

int isOperand(char x) 
{
    if ((x >= 'a' && x <= 'z') || (x >= 'A' && x <= 'Z') || (x >= '0' && x <= '9')) {
        return 1; 
    } else {
        return 0;  
    }
}

int isOperator(char x) 
{
    if (x == '+' || x == '-' || x == '*' || x == '/') {
        return 1; 
    } else {
        return 0; 
    }
}

void postfixtoinfix(char Exp[]) 
{
    int l = strlen(Exp);
    char x;
    char op1[30], op2[30], E1[30];

    for (int i = 0; i <= l-1; i++) {
        x = Exp[i];

        if (isOperand(x)) {
            char temp[2] = {x, '\0'};
            push(temp);
        } else if (isOperator(x)) {
            pop(op1); 
            pop(op2); 

            E1[0] = '\0';  
            strcat(E1, "(");
            strcat(E1, op2);
            
            char temp[2] = {x, '\0'};
            strcat(E1, temp);

            strcat(E1, op1);
            strcat(E1, ")");

            push(E1);
        }
    }

    printf("Infix expression: %s\n", stack[top]);
}


void postfixtoprefix(char Exp[]) 
{
    int l = strlen(Exp);
    char x;
    char op1[30], op2[30], E1[60];  

    for (int i = 0; i <= l-1; i++) {
        x = Exp[i];

        if (isOperand(x)) {
            char temp[2] = {x, '\0'};
            push(temp);
        } else if (isOperator(x)) {
            pop(op1); 
            pop(op2); 

            E1[0] = '\0';
            char temp[2] = {x, '\0'};
            strcat(E1, temp);    // operator first
            strcat(E1, op2);     // second popped operand
            strcat(E1, op1);     // first popped operand

            push(E1);
        }
    }

    printf("Prefix expression: %s\n", stack[top]);
}


void prefixtoinfix(char Exp[]) 
{
    int l = strlen(Exp);
    char x;
    char op1[30], op2[30], E1[60];

    for (int i = l-1; i >= 0; i--) {
        x = Exp[i];

        if (isOperand(x)) {
            char temp[2] = {x, '\0'};
            push(temp);
        } else if (isOperator(x)) {
            pop(op1);
            pop(op2);

            E1[0] = '\0';
            strcat(E1, "(");
            strcat(E1, op1);
            
            char temp[2] = {x, '\0'};
            strcat(E1, temp);

            strcat(E1, op2);
            strcat(E1, ")");

            push(E1);
        }
    }

    printf("Prefix to infix expression: %s\n", stack[top]);
}


void prefixtopostfix(char Exp[]) 
{
    int l = strlen(Exp);
    char x;
    char op1[30], op2[30], E1[60];

    for (int i = l-1; i >= 0; i--) {
        x = Exp[i];

        if (isOperand(x)) {
            char temp[2] = {x, '\0'};
            push(temp);
        } else if (isOperator(x)) {
            pop(op1);
            pop(op2);

            E1[0] = '\0';
            strcat(E1, op1);
            strcat(E1, op2);

            char temp[2] = {x, '\0'};
            strcat(E1, temp);

            push(E1);
        }
    }

    printf("Prefix to postfix expression: %s\n", stack[top]);
}


int main() 
{
    int choice;

    do 
    {
        printf("\n--- Stack Menu ---\n");
        printf("1. Enter expression\n");
        printf("2. Postfix to Infix\n");
        printf("3. postfix to prefix\n");
        printf("4. prefix to Infix\n");
        printf("5. prefix to postfix\n");
        
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) 
        {
            case 1:
                enterexp();
                break;
            case 2:
                postfixtoinfix(Exp);  
                break;
            case 3:
                postfixtoprefix(Exp);  
                break;
            case 4:
                prefixtoinfix(Exp);  
                break;
            case 5:
                prefixtopostfix(Exp);  
                break;
            case 6:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }

    } while(choice != 6);

    return 0;
}