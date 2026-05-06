#ifndef AVL_H
#define AVL_H

#include <stdlib.h>

typedef enum boolean
{
    true,
    false
} t_boolean;

typedef struct node
{
    void *value;
    struct node *left;
    struct node *right;
    int height;
} t_node;

typedef struct avl
{
    t_node *root;
    int size;
    int (*cmp)(void *, void *);
} t_avl;










#endif