#include "search.h"


static int insert_result(result_t **head, const char *filename)
{
    result_t *temp = *head;

    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            temp->match_count++;
            return SUCCESS;
        }

        temp = temp->link;
    }

    result_t *newnode = malloc(sizeof(result_t));

    if (newnode == NULL)
        return FAILURE;

    strcpy(newnode->filename, filename);
    newnode->match_count = 1;
    newnode->link = *head;
    *head = newnode;

    return SUCCESS;
}


static void free_results(result_t *head)
{
    while (head != NULL)
    {
        result_t *temp = head;
        head = head->link;
        free(temp);
    }
}


static void sort_results(result_t **head)
{
    result_t *sorted = NULL;

    while (*head != NULL)
    {
        result_t *node = *head;
        *head = node->link;

        result_t *temp = sorted;
        result_t *prev = NULL;

        while (temp != NULL &&
              (temp->match_count > node->match_count ||
              (temp->match_count == node->match_count &&
               strcmp(temp->filename, node->filename) < 0)))
        {
            prev = temp;
            temp = temp->link;
        }

        node->link = temp;

        if (prev == NULL)
            sorted = node;
        else
            prev->link = node;
    }

    *head = sorted;
}


static int search_word(const char *word, result_t **result_head)
{
    int index = get_index(word);

    mainnode_t *main_temp = hash_table[index].link;

    while (main_temp != NULL && strcmp(main_temp->word, word) <0)
    {
        main_temp = main_temp->mainlink;
    }
    
    if (main_temp == NULL || strcmp(main_temp->word, word) != 0)
    {
        return SUCCESS;
    }

    subnode_t *sub_temp = main_temp->sublink;

    while (sub_temp != NULL)
    {
        if (insert_result(result_head,
                          sub_temp->filename) == FAILURE)
        {
            return FAILURE;
        }

        sub_temp = sub_temp->sublink;
    }
    return SUCCESS;
}


static void display_results(result_t *head)
{
    if (head == NULL)
    {
        printf("\nNo matching files found.\n");
        return;
    }

    printf("\n========== SEARCH RESULTS ==========\n");

    int rank = 1;

    while (head != NULL)
    {
        printf("\nRank        : %d", rank);
        printf("\nFilename    : %s", head->filename);
        printf("\nWord Matches: %d\n", head->match_count);

        head = head->link;
        rank++;
    }

    printf("\n====================================\n");
}


int search_database(void)
{
    char input[MAX_QUERY_LENGTH];

    char seen[MAX_QUERY_WORDS][25];
    int seen_count = 0;

    result_t *result_head = NULL;

    printf("\nEnter the word or sentence to search: ");

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    if (fgets(input, sizeof(input), stdin) == NULL)
        return FAILURE;

    int i = 0;
    char word[25];

    for (int j = 0; ; j++)
    {
        ch = (unsigned char)input[j];

        if (isalpha(ch))
        {
            if (i < 24)
                word[i++] = (char)tolower(ch);
        }
        else
        {
            if (i > 0)
            {
                word[i] = '\0';

                int duplicate = 0;

                for (int k = 0; k < seen_count; k++)
                {
                    if (strcmp(seen[k], word) == 0)
                    {
                        duplicate = 1;
                        break;
                    }
                }

                if (!duplicate)
                {
                    if (seen_count >= MAX_QUERY_WORDS)
                    {
                        printf("Maximum query words reached.\n");
                        break;
                    }

                    strcpy(seen[seen_count++], word);

                    if (search_word(word, &result_head) == FAILURE)
                    {
                        free_results(result_head);
                        return FAILURE;
                    }
                }

                i = 0;
            }

            if (ch == '\0' || ch == '\n')
                break;
        }
    }

    if (seen_count == 0)
    {
        printf("Please enter a valid search word.\n");
        return SUCCESS;
    }

    sort_results(&result_head);
    display_results(result_head);
    free_results(result_head);

    return SUCCESS;
}
