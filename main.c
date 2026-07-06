/*
Description : 
Name : Nitish Balan M
Reg.NO : 25048_016
Date : 27/06/2026
Project : APC - Arbitrary Precision Calculator
*/

#include "apc.h"

int main(int argc, char *argv[])
{
    dll *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;

    if (argc != 4) 
    {
        printf("Usage: ./apc <num1> <operator> <num2>\n");
        return -1;
    }
    
    char *str1 = argv[1];
    char *str2 = argv[3];
    char oper = argv[2][0];

    int sign1 = 1; // 1 for positive, -1 for negative
    int sign2 = 1;
    int signR = 1; // Result sign

    // 1. Extract Signs and Validate String 1
    int i = 0;
    if (str1[0] == '-') 
    { 
        sign1 = -1; 
        i++; 
    }

    else if (str1[0] == '+') 
    { 
        sign1 = 1; 
        i++; 
    }
    
    while(str1[i] != '\0')
    {
        if (str1[i] < '0' || str1[i] > '9') 
        {
            printf("Error: Invalid characters in Operand 1.\n");
            return -1;
        }
        insert_last(&head1, &tail1, str1[i] - '0'); 
        i++;
    }

    // 2. Extract Signs and Validate String 2
    i = 0;
    if (str2[0] == '-') 
    { 
        sign2 = -1; 
        i++; 
    }
    
    else if (str2[0] == '+') 
    { 
        sign2 = 1; 
        i++; 
    }
    
    while(str2[i] != '\0')
    {
        if (str2[i] < '0' || str2[i] > '9') 
        {
            printf("Error: Invalid characters in Operand 2.\n");
            return -1;
        }
        insert_last(&head2, &tail2, str2[i] - '0');
        i++;
    }

    // Clean leading zeros just in case user entered "0007"
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    // 3. Mathematical Sign Routing
    switch(oper)
    {
        case '+':
            if (sign1 == sign2) 
            {
                // +A + +B  OR  -A + -B
                addition(tail1, tail2, &headR, &tailR);
                signR = sign1; 
            } 
            
            else if (sign1 == 1 && sign2 == -1) 
            {
                // +A + -B is just A - B
                subtraction(tail1, tail2, &headR, &tailR);
                signR = (compare_lists(tail1, tail2) == OPERAND2) ? -1 : 1;
            } 
            
            else 
            {
                // -A + +B is just B - A
                subtraction(tail2, tail1, &headR, &tailR); // Notice we swap tail2 and tail1
                signR = (compare_lists(tail2, tail1) == OPERAND2) ? -1 : 1;
            }
            break;

        case '-':
            if (sign1 != sign2) 
            {
                // +A - -B is A + B  OR  -A - +B is -(A + B)
                addition(tail1, tail2, &headR, &tailR);
                signR = sign1;
            } 
            
            else if (sign1 == 1 && sign2 == 1) 
            {
                // +A - +B
                subtraction(tail1, tail2, &headR, &tailR);
                signR = (compare_lists(tail1, tail2) == OPERAND2) ? -1 : 1;
            } 
            
            else 
            {
                // -A - -B is B - A
                subtraction(tail2, tail1, &headR, &tailR);
                signR = (compare_lists(tail2, tail1) == OPERAND2) ? -1 : 1;
            }
            break;

        case 'x':
        case '*':
            multiplication(tail1, tail2, &headR, &tailR);
            signR = (sign1 == sign2) ? 1 : -1;
            break;

        case '/':
            if (head2 != NULL && head2->data == 0 && head2->next == NULL) 
            {
                printf("Error: Division by zero is undefined.\n");
                return -1;
            }
            division(head1, head2, &headR, &tailR);
            signR = (sign1 == sign2) ? 1 : -1;
            break;

        default:
            printf("Invalid operator\n");
            return -1;
    }
    
    // Clean up result and print
    remove_pre_zeros(&headR);
    
    // If the answer is literally 0, don't print a negative sign (-0)
    if (headR != NULL && headR->data == 0 && headR->next == NULL) 
    {
        signR = 1; 
    }

    // Print the final result with its proper sign
    if (signR == -1) 
    {
        printf("-");
    }
    print_list(headR); 

    return 0;
}