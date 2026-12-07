#ifndef SEARCH_H
#define SEARCH_H

#include "database.h"

#define MAX_QUERY_LENGTH 1024
#define MAX_QUERY_WORDS 128

typedef struct result
{
    char filename[20];
    int match_count;
    struct result *link;
} result_t;


int search_database(void);
void display_search_results(void);

#endif