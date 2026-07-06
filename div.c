#include "apc.h"

void division(dll *head1, dll *head2, dll **headR, dll **tailR)
{
    // Clean up any leading zeros (e.g., 0072 -> 72)
    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    // If Division by Zero
    if (head2 != NULL && head2 -> data == 0 && head2 -> next == NULL)
    {
        printf("Error: Division by zero is undefined.\n");
        return;
    }

    // Find the tails for both lists (required by subtraction and compare functions)
    dll *tail1 = head1;
    while (tail1 != NULL && tail1 -> next != NULL) 
    {
        tail1 = tail1->next;

    }
    dll *tail2 = head2;
    while (tail2 != NULL && tail2 -> next != NULL) 
    {
        tail2 = tail2 -> next;
    }

    // Initialize result (quotient) to 0
    insert_first(headR, tailR, 0);

    // Create a temporary list holding the value '1' to increment our quotient
    dll *oneHead = NULL, *oneTail = NULL;
    insert_last(&oneHead, &oneTail, 1);

    // We only need the tail for our running dividend!
    dll *currentDivTail = tail1;

    // Repeated Subtraction Loop
    // Continue ONLY if the dividend is greater than (OPERAND1) or equal to (SAME) the divisor
    while (compare_lists(currentDivTail, tail2) != OPERAND2)
    {
        // Add 1 to the quotient 
        dll *newQuotientHead = NULL, *newQuotientTail = NULL;
        addition(*tailR, oneTail, &newQuotientHead, &newQuotientTail);
        
        *headR = newQuotientHead;
        *tailR = newQuotientTail;

        //Subtract divisor from the current dividend 
        dll *newDivHead = NULL, *newDivTail = NULL;
        subtraction(currentDivTail, tail2, &newDivHead, &newDivTail);

        //Clean up the new dividend 
        remove_pre_zeros(&newDivHead);
        
        //Find the new tail for the updated dividend to use in the next loop check
        currentDivTail = newDivHead;
        while (currentDivTail != NULL && currentDivTail->next != NULL) 
        {
            currentDivTail = currentDivTail->next;
        }    
    }

}