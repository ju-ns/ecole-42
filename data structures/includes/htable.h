#ifndef HTABLE_H
#define HTABLE_H

#include <stdlib.h>

typedef enum boolean
{
    false,
    true
} t_boolean;

typedef struct s_entry
{
    char *key;
    void *value;
    struct s_entry *next;
} t_entry;

typedef struct htable
{
    t_entry **buckets;
    int size;
    int capacity;
    int (*hash)(char *, int);
} t_htable;



#endif