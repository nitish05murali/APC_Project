#include "apc.h"

void multiplication(dll *tail1, dll *tail2, dll **headR, dll **tailR)
{
    dll *ptr2 = tail2;
    int shift_count = 0;

    // Initialize the final result list with a single 0
    insert_first(headR, tailR, 0);

    // Iterate through the bottom number from right to left
    while (ptr2 != NULL)
    {
        int val2 = ptr2->data;
        dll *ptr1 = tail1;
        int carry = 0;

        // Create a temporary list for the current intermediate product
        dll *tempHead = NULL, *tempTail = NULL;

        // Add trailing zeros based on the current shift (ones, tens, hundreds place)
        for (int i = 0; i < shift_count; i++)
        {
            // Because we process right-to-left, inserting 0 first pushes it to the tail
            insert_first(&tempHead, &tempTail, 0);
        }

        // Multiply the entire top number (ptr1) by the single digit (val2)
        while (ptr1 != NULL || carry != 0)
        {
            int val1 = (ptr1 != NULL) ? ptr1->data : 0;
            
            int product = (val1 * val2) + carry;
            carry = product / 10;
            
            // Insert the last digit of the product into our temp list
            insert_first(&tempHead, &tempTail, product % 10);
            
            if (ptr1 != NULL) ptr1 = ptr1->prev;
        }

        // Add this intermediate product to our running total using your add function!
        dll *sumHead = NULL, *sumTail = NULL;
        addition(*tailR, tempTail, &sumHead, &sumTail);

        // Update the result pointers to point to our newly calculated sum
        *headR = sumHead;
        *tailR = sumTail;

        // Move to the next digit in the bottom number and increase the shift amount
        shift_count++;
        ptr2 = ptr2->prev;
    }
}