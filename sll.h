#ifndef SLL_H
#define SLL_H

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>

#define SUCCESS 1
#define FAILURE 0


typedef struct node
{
    char filename[30];
    struct node *link;
}Slist;

extern Slist *head;

void insert_at_last(Slist **, const char *);




#endif

