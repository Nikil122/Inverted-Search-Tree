#ifndef DATABASE_H
#define DATABASE_H

#include "sll.h"


typedef struct subnode
{
    int word_count;
    char filename[30];
    struct subnode *sublink;
}subnode_t;

typedef struct mainnode
{
    char word[25];
    int file_count;
    subnode_t *sublink;
    struct mainnode *mainlink;
}mainnode_t;

typedef struct hash
{
    int index;
    mainnode_t *link;
}hash_t;

extern hash_t hash_table[27];

void initialize_hash_table(void);
int create_database(Slist *);
int read_datafile(FILE *, const char *);
int insert_word(const char *, const char *);
void display_database(void);
int get_index(const char *);
void free_database(void);
int save_database(const char *);
int update_database(Slist **);

#endif
