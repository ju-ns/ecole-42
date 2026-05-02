#ifndef STACK_H
#define STACK_H

#include <stdlib.h>

typedef enum e_boll
{
    false,
    true
} t_boolean;

typedef struct t_node
{
    void    *value;
    struct t_node *next;
} node;

typedef struct stack
{
    node *top;
    node *base;
    int size;
} t_stack;




#endif