#include "apc.h"

void addition(dll *tail1, dll *tail2, dll **headR, dll **tailR)
{
    int carry = 0, sum, val1, val2;

    while (tail1 != NULL || tail2 != NULL || carry != 0)
    {
        // If tail1 contains any value, store it in val1. 
        // Else if the tail1 is NULL assign val1 = 0
        val1 = (tail1 != NULL) ? tail1 -> data : 0;

        // If tail2 contains any value, store it in val2. 
        // Else if the tail2 is NULL assign val2 = 0
        val2 = (tail2 != NULL) ? tail2 -> data : 0;

        sum = val1 + val2 + carry;
        carry = sum / 10; 
        sum = sum % 10;

        // Ensure we only insert ONCE per iteration
        if(insert_first(headR, tailR, sum) == FAILURE)
        {
            return; // Memory allocation failed
        }

        // Reassigning the tail with the previous value, if tail is not NULL
        if (tail1 != NULL) tail1 = tail1 -> prev;
        if (tail2 != NULL) tail2 = tail2 -> prev;
    }
}