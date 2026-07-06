#include "apc.h"

int compare_lists(dll *tail1, dll *tail2)
{
    int len1 = 0, len2 = 0;
    dll *head1 = NULL, *head2 = NULL;
    dll *temp1 = tail1, *temp2 = tail2;
    
    //To calculate the length of list 1
    while (temp1 != NULL) {
        head1 = temp1;
        len1++;
        temp1 = temp1 -> prev;
    }

    //To calculate the length of list 2
    while (temp2 != NULL) {
        head2 = temp2;
        len2++;
        temp2 = temp2 -> prev;
    }

    //If the nodes in list 1 is greater
    if (len1 > len2) 
    {
        return OPERAND1;
    }
    
    //If the nodes in list 2 is greater
    if (len2 > len1) 
    {
        return OPERAND2;
    }

    temp1 = head1;
    temp2 = head2;
    
    while (temp1 != NULL && temp2 != NULL) 
    {
        //If the data in the list 1 is greater
        if (temp1 -> data > temp2 -> data) 
        {
            return OPERAND1;
        }

        //If the data in the list 2 is greater
        if (temp1 -> data < temp2 -> data) 
        {
            return OPERAND2;
        }

        //Reassigning the temp to next
        temp1 = temp1 -> next;
        temp2 = temp2 -> next;
    }

    return SAME; 
}
