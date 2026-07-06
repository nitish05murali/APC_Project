#include "apc.h"

int insert_last(dll **head, dll **tail, int data)
{
    dll * temp = (dll *)malloc(sizeof(dll));
    
    if(temp == NULL)
    {
        return FAILURE;
    }

    temp -> data = data;
    temp -> prev = NULL;

    //If list is empty
    if(*head == NULL && *tail == NULL) 
    {
        temp -> next = NULL;
        *head = temp;
        *tail = temp;
    }

    //If list is not empty
    else
    {
        temp -> prev = *tail;
        (*tail) -> next = temp;
        *tail = temp;
    }
    return SUCCESS;
}

int insert_first(dll **head, dll **tail, int data)
{
    dll *temp = (dll *)malloc(sizeof(dll));

    if(temp == NULL)
    {
        return FAILURE;
    }

    temp -> data = data;
    temp -> prev = NULL;

    if(*head == NULL && *tail == NULL)
    {
        temp -> next = NULL;
        *head = temp;
        *tail = temp;
    }
    
    else
    {
        temp -> next = *head;
        (*head) -> prev = temp;
        *head = temp;
    }

    return SUCCESS;
}