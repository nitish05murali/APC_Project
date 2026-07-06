#include "apc.h"

void remove_pre_zeros(dll **head)
{
    // Check if list is empty
    if (head == NULL || *head == NULL) 
    {
        return;
    }

    // Traverse and remove leading zeros, ensuring we don't delete the last remaining zero 
    while (*head != NULL && (*head)->data == 0 && (*head)->next != NULL)
    {
        dll *temp = *head;
        *head = (*head) -> next;
        (*head) -> prev = NULL;
        free(temp);
    }
}