#ifndef DOUBLY_LINKED_LIST
#define DOUBLY_LINKED_LIST

#include <sdtlib.h>
#include "ft_printf.h"

typedef enum e_boll
{
    false,
    true
} t_boolean;

typedef struct t_node
{
    void *value;
    struct t_node *prev;
    struct t_node *next;
} node;


typedef struct dll
{
    node *tail;
    node *head;
    int length;

} doubly_linked_list;




#endif