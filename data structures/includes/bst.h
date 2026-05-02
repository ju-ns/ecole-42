#ifndef BST_H
#define BST_H

#include <stdlib.h>
#include "ft_printf.h"


typedef enum e_boolean
{
    false,
    true
} boolean;

typedef struct s_node
{
    void *value;
    struct s_node *right;
    struct s_node *left;
} node;

typedef struct t_bst
{
    node *root;
    int size;
    int (*cmp)(void *, void *);
} bst;



#endif