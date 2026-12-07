#include "database.h"
#include "validations.h"

hash_t hash_table[27];

void initialize_hash_table(void)
{
    for (int i = 0; i < 27; i++)
    {
        hash_table[i].index = i;
        hash_table[i].link = NULL;
    }
}

int get_index(const char *word)
{
    if (word == NULL || word[0] == '\0')
        return 26;

    if (word[0] >= 'A' && word[0] <= 'Z')
        return word[0] - 'A';

    if (word[0] >= 'a' && word[0] <= 'z')
        return word[0] - 'a';

    return 26;
}

int create_database(Slist *head)
{
        free_database();

    initialize_hash_table();

    Slist *temp=head;
    while(temp!=NULL)
    {
        FILE *fptr=fopen(temp->filename,"r");

        if(fptr==NULL)
        {
            printf("Unable to open %s\n",temp->filename);
            free_database();
            return FAILURE;
        }

        if (read_datafile(fptr, temp->filename) == FAILURE)
        {
            fclose(fptr);
            free_database();
            return FAILURE;
        }

        fclose(fptr);
        temp=temp->link;
    }
    return SUCCESS;
}

void free_database(void)
{
    for (int i = 0; i < 27; i++)
    {
        mainnode_t *main_temp = hash_table[i].link;

        while (main_temp != NULL)
        {
            mainnode_t *main_next = main_temp->mainlink;

            subnode_t *sub_temp = main_temp->sublink;

            while (sub_temp != NULL)
            {
                subnode_t *sub_next = sub_temp->sublink;
                free(sub_temp);
                sub_temp = sub_next;
            }

            free(main_temp);
            main_temp = main_next;
        }

        hash_table[i].link = NULL;
    }
}


int read_datafile(FILE *fptr, const char *filename)
{
    char word[25];
    int i = 0, ch;

    while ((ch = fgetc(fptr)) != EOF)
    {
        if (isalpha((unsigned char)ch))
        {
            if (i < 24)
            {
                word[i++] =(char)tolower((unsigned char)ch);
            }
        }
        else
        {
            if (i > 0)
            {
                word[i] = '\0';

                if (insert_word(word, filename) == FAILURE)
                    return FAILURE;

                i = 0;
            }
        }
    }

    if (i > 0)
    {
        word[i] = '\0';

        if (insert_word(word, filename) == FAILURE)
            return FAILURE;
    }
    if(ferror(fptr))
    {
        return FAILURE;
    }
    return SUCCESS;
}


int insert_word(const char *word, const char *filename)
{
    if (word == NULL || filename == NULL || word[0] == '\0')
        return FAILURE;

    int index = get_index(word);

    mainnode_t *temp = hash_table[index].link;
    mainnode_t *prev = NULL;

    while (temp != NULL && strcmp(temp->word, word) < 0 )
    {
        prev = temp;
        temp = temp->mainlink;
    }

    if (temp != NULL && strcmp(temp->word, word) == 0)
    {
        subnode_t *sub_temp = temp->sublink;
        subnode_t *sub_prev=NULL;

        while (sub_temp != NULL)
        {
            if (strcmp(sub_temp->filename, filename) == 0)
            {
                sub_temp->word_count++;
                return SUCCESS;
            }
            
            sub_prev = sub_temp;
            sub_temp = sub_temp->sublink;
        }

        subnode_t *new_sub = malloc(sizeof(subnode_t));

        if (new_sub == NULL)
            return FAILURE;

        strcpy(new_sub->filename, filename);
        new_sub->word_count = 1;
        new_sub->sublink = NULL;

        if (sub_prev == NULL)
        {
            temp->sublink = new_sub;
        }
        else
        {
            sub_prev->sublink=new_sub;
        }

        temp->file_count++;

        return SUCCESS;
    }

    mainnode_t *newmain = malloc(sizeof(mainnode_t));

    if (newmain == NULL)
        return FAILURE;

    subnode_t *new_sub = malloc(sizeof(subnode_t));

    if (new_sub == NULL)
    {
        free(newmain);
        return FAILURE;
    }

    strcpy(newmain->word, word);
    newmain->file_count = 1;

    strcpy(new_sub->filename, filename);
    new_sub->word_count = 1;
    new_sub->sublink = NULL;

    newmain->sublink = new_sub;

    newmain->mainlink=temp;

    if (prev == NULL)
    {
        hash_table[index].link = newmain;
    }
    else
    {
        prev->mainlink = newmain;
    }

    return SUCCESS;
}



void display_database(void)
{
    printf("\n========== DATABASE CONTENT ==========\n");

    for (int i = 0; i < 27; i++)
    {
        mainnode_t *main_temp = hash_table[i].link;

        printf("\n[%2d] : ", hash_table[i].index);

        if (main_temp == NULL)
        {
            printf("Empty\n");
            continue;
        }

        while (main_temp != NULL)
        {
            printf("\nWord      : %s", main_temp->word);
            printf("\nFile Count: %d\n", main_temp->file_count);

            subnode_t *sub_temp = main_temp->sublink;

            while (sub_temp != NULL)
            {
                printf("    %-20s : %d\n",
                       sub_temp->filename,
                       sub_temp->word_count);

                sub_temp = sub_temp->sublink;
            }

            main_temp = main_temp->mainlink;
        }
    }

    printf("\n======================================\n");
}



int save_database(const char *filename)
{
    if (filename == NULL)
        return FAILURE;

    FILE *fptr = fopen(filename, "w");

    if (fptr == NULL)
    {
        printf("Unable to create database file.\n");
        return FAILURE;
    }

    for (int i = 0; i < 27; i++)
    {
        mainnode_t *main_temp = hash_table[i].link;

        while (main_temp != NULL)
        {
            int total_count = 0;

            subnode_t *sub_temp = main_temp->sublink;

            while (sub_temp != NULL)
            {
                total_count += sub_temp->word_count;
                sub_temp = sub_temp->sublink;
            }

            fprintf(fptr, "#:%d:%s:%d",i,main_temp->word,total_count);

            sub_temp = main_temp->sublink;

            while (sub_temp != NULL)
            {
                fprintf(fptr, ":%s:%d",sub_temp->filename,sub_temp->word_count);

                sub_temp = sub_temp->sublink;
            }

            fprintf(fptr, ":#\n");

            main_temp = main_temp->mainlink;
        }
    }

    if (ferror(fptr))
    {
        fclose(fptr);
        printf("Error while writing database.\n");
        return FAILURE;
    }

    if (fclose(fptr) != 0)
    {
        printf("Error while closing database file.\n");
        return FAILURE;
    }

    return SUCCESS;
}


int update_database(Slist **head)
{
    char filename[30];

    printf("\nEnter the new filename: ");

    scanf("%s", filename);

    if(is_txt(filename)==FAILURE) 
    {
        printf("Error: '%s' is not a .txt file. Skipping.\n", filename);
        return FAILURE;
    }

    // the file must exist
    if(file_exists(filename)==FAILURE) 
    {
        printf("Error: '%s' does not exist. Skipping.\n", filename);
        return FAILURE;
    }

    // the file must not be a duplicate
    if(is_duplicate(*head,filename)==true) 
    {
        printf("Error: '%s' is a duplicate file. Skipping.\n", filename);
        return FAILURE;
    }

    insert_at_last(head,filename);
        
    printf("\nFile added successfully.\n");

    if (create_database(*head) == FAILURE)
    {
        printf("Error: Database update failed.\n");
        return FAILURE;
    }

    printf("\nDatabase updated successfully.\n");

    return SUCCESS;
}
