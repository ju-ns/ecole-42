#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdlib.h>
#include "ft_printf.h"

typedef enum e_boll
{
    false,
    true
} t_boolean;

typedef struct  t_node
{
    void *data;
    struct t_node *next;

} node;

typedef struct t_linked_list
{
    node *head;
    node *tail;
    int length;
} linked_list;


#endif