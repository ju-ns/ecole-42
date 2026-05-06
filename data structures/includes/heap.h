#ifndef HEAP_H
#define HEAP_H

#include <stdlib.h>

typedef enum boolean
{
    false,
    true
} t_boolean;

typedef struct heap
{
    void **data;
    int size;
    int capacity;
    int (*cmp)(void *, void *);
} t_heap;

