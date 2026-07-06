#include "apc.h"

void subtraction(dll *tail1, dll *tail2, dll **headR, dll **tailR)
{
    int borrow = 0, diff, val1, val2;
    int swap = 0;

    int cmp = compare_lists(tail1, tail2);

    // If both lists are exactly equal, the result is just 0
    if (cmp == SAME) 
    {
        insert_first(headR, tailR, 0);
        return;
    }

    // If List 2 is greater, swap the tail pointers 
    if (cmp == OPERAND2) 
    {
        swap = 1;
        dll *tempTail = tail1;
        tail1 = tail2;
        tail2 = tempTail;
    }

    while (tail1 != NULL || tail2 != NULL)
    {
        val1 = (tail1 != NULL) ? tail1 -> data : 0;
        val2 = (tail2 != NULL) ? tail2 -> data : 0;

        diff = val1 - val2 - borrow;

        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_first(headR, tailR, diff);

        if (tail1 != NULL) tail1 = tail1 -> prev;
        if (tail2 != NULL) tail2 = tail2 -> prev;
    }
}