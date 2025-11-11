#include <stdio.h>
#define MAXSIZE 100

char stack[MAXSIZE];
int top = -1;
char infixExp[MAXSIZE] = "";

void enterInfix()
{
    printf("Enter infix expression: ");
    scanf(" %[^\n]", infixExp);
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

void push(char item)
{
    if (isFull())
    {
        printf("Stack is full.\n");
    }
    else
    {
        top = top + 1;
        stack[top] = item;
    }
}

char pop()  
{
    char temp;
    if (isEmpty())
    {
        printf("Stack is empty.\n");
        return '\0';
    }
    else
    {
        temp = stack[top];
        top = top - 1;
        return temp;
    }
}

int icp(char ch)
{
    if(ch=='+' || ch=='-')
        return 1;
    if(ch=='*' || ch=='/')
        return 2;
    if(ch=='^' )
        return 4;
    if(ch=='(' )
        return 5;
    else
        return 0;
}
       
int isp( char ch)
{
    if(ch=='+' || ch=='-')
        return 1;
    if(ch=='*' || ch=='/')
        return 2;
    if(ch=='^' )
        return 3;
    else
        return 0;
}

int icp1(char ch)
{
    if(ch=='+' || ch=='-')
        return 1;
    if(ch=='*' || ch=='/')
        return 2;
    if(ch=='^' )
        return 3;
    if(ch=='(' )
        return 5;
    else
        return 0;
}
       
int isp1( char ch)
{
    if(ch=='+' || ch=='-')
        return 1;
    if(ch=='*' || ch=='/')
        return 2;
    if(ch=='^' )
        return 4;
    else
        return 0;
}
void infpost()  
{
    char postexp[MAXSIZE * 2];  
    int k = 0;
    int i = 0;
    char tkn = infixExp[i];
    top = -1;  

    while(tkn!='\0')
    {
        if ((tkn >= 'A' && tkn <= 'Z') ||
            (tkn >= 'a' && tkn <= 'z') ||
            (tkn >= '0' && tkn <= '9'))
        {
            postexp[k] = tkn;
            k++;
        }
        else//1
        {
            if(tkn == '(')
            {
                push('(');
            }
            else if (tkn == ')')
            {
                char temp = pop();
                while(temp != '(' && temp != '\0')
                {
                    postexp[k] = temp;
                    k++;
                    temp = pop();
                }
            }
            else
            {
                while(!isEmpty() && isp(stack[top]) >= icp(tkn))
                {
                    postexp[k] = pop();
                    k++;
                }
                push(tkn);
            }
        }
        i++;
        tkn = infixExp[i];
    }
    while(!isEmpty())
    {
        postexp[k] = pop();
        k++;
    }
    postexp[k] = '\0';
    printf("Postfix Expression: %s\n", postexp);
}

void reverseStr(char str[])
{
    int len = 0;
    while(str[len] != '\0')  
        len++;

    int i;
    char temp;
    for(i=0; i<len/2; i++)
    {
        temp = str[i];
        str[i] = str[len-i-1];
        str[len-i-1] = temp;
    }
}

void infixToPrefix()
{
    char revInfix[MAXSIZE];
    int j = 0;
    while(infixExp[j] != '\0')
    {
        revInfix[j] = infixExp[j];
        j++;
    }
    revInfix[j] = '\0';

    reverseStr(revInfix);

    for(int i = 0; revInfix[i] != '\0'; i++)
    {
        if(revInfix[i] == '(')
            revInfix[i] = ')';
        else if(revInfix[i] == ')')
            revInfix[i] = '(';
    }

    char postexp[MAXSIZE * 2];
    int k = 0;
    int i = 0;
    char tkn = revInfix[i];
    top = -1;

    while(tkn != '\0')
    {
        if ((tkn >= 'A' && tkn <= 'Z') ||
            (tkn >= 'a' && tkn <= 'z') ||
            (tkn >= '0' && tkn <= '9'))
        {
            postexp[k++] = tkn;
        }
        else
        {
            if(tkn == '(')
            {
                push('(');
            }
            else if(tkn == ')')
            {
                char temp = pop();
                while(temp != '(' && temp != '\0')
                {
                    postexp[k++] = temp;
                    temp = pop();
                }
            }
            else
            {
                while(!isEmpty() && isp1(stack[top]) > icp1(tkn))
                {
                    postexp[k++] = pop();
                }
                push(tkn);
            }
        }
        i++;
        tkn = revInfix[i];
    }

    while(!isEmpty())
    {
        postexp[k++] = pop();
    }
    postexp[k] = '\0';

    // Reverse postfix to get prefix
    reverseStr(postexp);

    printf("Prefix Expression: %s\n", postexp);
}



int main()
{
    int choice;

    do
    {
        printf("\n--- Stack Menu ---\n");
        printf("1. Enter infix expression\n");
        printf("2. Infix to Postfix\n");
        printf("3. Infix to Prefix\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                enterInfix();
                break;
            case 2:
                infpost();
                break;
            case 3:
                infixToPrefix();
                break;
            case 4:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }

    } while(choice != 4);

    return 0;