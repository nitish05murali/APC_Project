#include "apc.h"

void print_list(dll *head)
{
    if(head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    else
    {
        while(head != NULL)
        {
            printf("%d", head -> data);
            head = head -> next;
        }
        printf("\n");
    }
}