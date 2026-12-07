#include "validations.h"


int is_txt(const char *filename)
{
    if(filename==NULL)
    {
        return FAILURE;
    }
    char *ext=strrchr(filename,'.');
    if(ext !=NULL && strcmp(ext,".txt")==0)
    {
        return SUCCESS;
    }
    return FAILURE;
}

int file_exists(const char *filename)
{
    if(filename==NULL)
    {
        return FAILURE;
    }
    FILE *fptr=fopen(filename,"r");
    if(fptr==NULL)
    {
        return FAILURE;
    }
    fseek(fptr,0,SEEK_END);

    long size=ftell(fptr);
    fclose(fptr);
    if(size<=0)
    {
        return FAILURE;
    }
    return SUCCESS;
}


int is_duplicate(Slist *head,const char *filename)
{
    while(head !=NULL)
    {
        if(strcmp(head->filename,filename)==0)
        {
            return SUCCESS;
        }
        head=head->link;
    }
    return FAILURE;
}