#ifndef QUEUE_H
#define QUEUE_H

#include <stdlib.h>
#include "ft_printf.h"

typedef enum e_boll
{
    false,
    true
} t_boolean;


typedef struct queue
{
    void **data;
    int front;
    int back;
    int size;
    int capacity;
} t_queue;



#endif