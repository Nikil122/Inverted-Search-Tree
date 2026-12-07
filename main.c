#include "sll.h"
#include "validations.h"
#include "database.h"
#include "search.h"

Slist *head=NULL;

int main(int argc, char *argv[])
{
    if (argc < 2) 
    {
        printf("Error: No files provided. Input must contain atleast one txt file.\n");
        printf("eg : ./a.out file1.txt file2.txt ......\n");
        return FAILURE;
    }

    int file_count=0;
    for(int i=1;i<argc;i++)
    {
        const char *filename = argv[i];

        // the file must be .txt file
        if(is_txt(filename)==FAILURE) 
        {
            printf("Error: '%s' is not a .txt file. Skipping.\n", filename);
            continue;
        }

        // the file must exist
        if(file_exists(filename)==FAILURE) 
        {
            printf("Error: '%s' does not exist. Skipping.\n", filename);
            continue;
        }

        // the file must not be a duplicate
        if(is_duplicate(head,filename)==true) 
        {
            printf("Error: '%s' is a duplicate file. Skipping.\n", filename);
            continue;
        }

        insert_at_last(&head,filename);
        file_count++;
    }

    if(file_count == 0)
    {
        printf("Error: No files passed validations.\n");
        return FAILURE;
    }
    
    int choice;
    do
    {
        printf("\n");
        printf("1.Create Database\n");
        printf("2.Display Database\n");
        printf("3.Search Database\n");
        printf("4.Update Database\n");
        printf("5.Save Database\n");
        printf("6.Exit\n");

        printf("Enter your choice : ");
        if(scanf("%d",&choice)!=1)
        {
            printf("Invalid input.Enter a number\n");
            int ch;
            while((ch=getchar())!='\n' && ch!=EOF);
            continue;
        }

        switch(choice)
        {
            case 1:
                if(create_database(head)==SUCCESS)
                {
                    printf("Database created successfully.\n");
                }
                else
                {
                    printf("Database creation failed.\n");
                }
                break;
            case 2:
                display_database();
                break;
            case 3:
                search_database();
                break;

            case 4:
                if (update_database(&head) == SUCCESS)
                {
                    printf("\nUpdate completed successfully.\n");
                }
                break;

            case 5:
                if (save_database("Database.txt") == SUCCESS)
                {
                    printf("\nDatabase saved successfully to Database.txt\n");
                }
                break;
            
            case 6:
                printf("\nExiting InvertedSearch...\n");
                break;
            default:
                printf("Invalid choice. Please select value between 1 and 6.");
                break;
        }
    }while(choice!=6);
    free_database();

    while (head != NULL)
    {
        Slist *temp = head;
        head = head->link;
        free(temp);
    }
}