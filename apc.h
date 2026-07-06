#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SUCCESS     1
#define FAILURE     0

#define SAME        0
#define OPERAND1    1
#define OPERAND2    2

typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;
} dll;

void addition(dll *tail1, dll *tail2, dll **headR, dll **tailR);
void subtraction(dll *tail1, dll *tail2, dll **headR, dll **tailR);
void multiplication(dll *tail1, dll *tail2, dll **headR, dll **tailR);
void division(dll *head1, dll *head2, dll **headR, dll **tailR);

int cla_validation(int argc, char *argv[]);
void create_list(char *opr, dll **head, dll **tail);

int insert_first(dll **head, dll **tail, int data);
int insert_last(dll **head, dll **tail, int data);
int delete_list(dll **head, dll **tail);
void print_list(dll *head);

int compare_lists(dll *tail1, dll *tail2);
int list_len(dll *head);
void remove_pre_zeros(dll **head);

#endif