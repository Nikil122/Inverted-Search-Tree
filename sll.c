#include "sll.h"

void insert_at_last(Slist **head, const char *filename)
{
    Slist *new = malloc(sizeof(Slist));

    if(new == NULL)
        return;

    strncpy(new->filename, filename,sizeof(new->filename)-1);
    new->filename[sizeof(new->filename) - 1] = '\0';
    new->link = NULL;

    if(*head == NULL)
    {
        *head = new;
        return;
    }

    Slist *temp = *head;

    while(temp->link != NULL)
    {
        temp = temp->link;
    }

    temp->link = new;
}